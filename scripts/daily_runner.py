#!/usr/bin/env python3
"""Daily workflow: locking, git sync, problem selection, checkpoints, and reports.

Typical run:
    daily_runner.py start                       # lock, identity check, sync, open today's record
    daily_runner.py propose                     # full-day plan meeting the remaining quota
    daily_runner.py candidates --lang cpp --difficulty Hard
    daily_runner.py fetch 5 33                  # official metadata, interface, constraints
    daily_runner.py plan --lang cpp 5 33
    daily_runner.py record --lang cpp 5         # validate and checkpoint one solution
    daily_runner.py finish                      # mark the day complete if quotas are met
    daily_runner.py report
    daily_runner.py schedule                    # random start time for the next run
    daily_runner.py identity [--commit SHA]     # verify git and GitHub identity
"""

from __future__ import annotations

import argparse
import html
import json
import os
import random
import re
import shutil
import socket
import ssl
import subprocess
import sys
import time
import urllib.error
import urllib.request
from datetime import datetime, timedelta
from pathlib import Path
from zoneinfo import ZoneInfo

ROOT = Path(__file__).resolve().parent.parent
PROGRESS = ROOT / "metadata" / "progress.json"
PROBLEMS = ROOT / "metadata" / "problems.json"
LOCK = ROOT / ".runner.lock"
CACHE = ROOT / ".cache" / "problem_list.json"
TZ = ZoneInfo("America/Edmonton")
# Each entry applies from its start date; a day keeps the quota it was opened with.
QUOTA_SCHEDULE = [
    ("2026-12-15", {"cpp": {"Medium": 5, "Hard": 2}, "python": {"Medium": 3, "Hard": 2}}, None),
    ("2026-12-16", {"cpp": {"Medium": 5, "Hard": 7}, "python": {"Medium": 5, "Hard": 7}}, 7 / 12),
]
QUOTA = QUOTA_SCHEDULE[-1][1]
MIN_HARD_SHARE = QUOTA_SCHEDULE[-1][2]
DIFFICULTIES = ("Medium", "Hard")
DIRS = {"cpp": ("C++", "cpp"), "python": ("Python", "py")}
# Longer than one hard problem without runner calls; a crashed run never blocks the next day.
LOCK_STALE_MINUTES = 120
NEWEST_EXCLUDED = 8
# One scheduled run a day; the scheduler adds up to ~15 minutes of dispatch delay, so starts end at 09:44.
START_WINDOW = (5 * 60, 9 * 60 + 45)
API = "https://leetcode.com/graphql"
USER_AGENT = "Mozilla/5.0 (compatible; leetcode-practice-runner/1.0)"
REPO = "samsonliu11/LeetCodePractice"
EXPECTED_IDENTITY = {"name": "Samson Liu", "email": "242548413+samsonliu11@users.noreply.github.com",
                     "github": "samsonliu11"}
IDENTITY_ENV = ("GIT_AUTHOR_NAME", "GIT_AUTHOR_EMAIL", "GIT_COMMITTER_NAME", "GIT_COMMITTER_EMAIL", "EMAIL")

# Selection groups (in priority order) and the LeetCode tag slugs that map to them.
PRIORITY_GROUPS = {
    "Advanced Dynamic Programming": {"dynamic-programming", "memoization"},
    "Graph Algorithms": {"graph", "topological-sort", "strongly-connected-component", "biconnected-component",
                         "eulerian-circuit", "minimum-spanning-tree", "union-find", "bipartite-graph"},
    "Segment Trees and Fenwick Trees": {"segment-tree", "binary-indexed-tree"},
    "Advanced String Algorithms": {"string-matching", "rolling-hash", "suffix-array", "hash-function", "manacher"},
    "Bitmask DP": {"bitmask"},
    "Computational Geometry": {"geometry", "line-sweep"},
    "Advanced Greedy Algorithms": {"greedy"},
    "Shortest Paths and Network Flow": {"shortest-path", "maximum-flow", "minimum-cost-flow", "flow-network",
                                        "matching-graph", "maximum-matching"},
    "Mathematical Algorithms": {"number-theory", "combinatorics", "game-theory", "probability-and-statistics"},
    "Advanced Data Structures": {"ordered-set", "trie", "monotonic-queue", "monotonic-stack", "heap-priority-queue",
                                 "doubly-linked-list"},
}
# Design problems in these groups are algorithmic; other design/simulation work is mostly implementation length.
ALGORITHMIC_DESIGN_GROUPS = {"Segment Trees and Fenwick Trees", "Advanced String Algorithms", "Graph Algorithms",
                             "Advanced Dynamic Programming", "Advanced Data Structures"}
IMPLEMENTATION_HEAVY_TAGS = {"simulation"}
# Acceptance rate (percent) at or below which a problem counts as algorithmically challenging.
CHALLENGE_AC_RATE = {"Medium": 50.0, "Hard": 45.0}
# Tag-set Jaccard similarity at or above which a candidate duplicates a problem already planned that day.
SAME_DAY_SIMILARITY = 0.75
# Randomized and sampling problems have no fixed expected output, so examples cannot verify them.
UNSUPPORTED_TAGS = {"interactive", "concurrency", "database", "shell", "randomized", "rejection-sampling",
                    "reservoir-sampling"}


# ---------------------------------------------------------------- utilities

def now() -> datetime:
    return datetime.now(TZ).replace(microsecond=0)


def today() -> str:
    return now().date().isoformat()


def load(path: Path, default):
    return json.loads(path.read_text()) if path.exists() else default


def save(path: Path, data) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(".tmp")
    tmp.write_text(json.dumps(data, indent=2, sort_keys=False) + "\n")
    tmp.replace(path)


def git(*args: str, check: bool = False) -> tuple[int, str]:
    proc = subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True)
    if check and proc.returncode != 0:
        raise SystemExit(f"git {' '.join(args)} failed:\n{proc.stderr.strip()}")
    return proc.returncode, (proc.stdout + proc.stderr).strip()


def graphql(query: str, variables: dict, retries: int = 4) -> dict:
    body = json.dumps({"query": query, "variables": variables}).encode()
    request = urllib.request.Request(API, data=body, headers={
        "Content-Type": "application/json", "Referer": "https://leetcode.com", "User-Agent": USER_AGENT,
    })
    delay = 2.0
    for attempt in range(retries):
        try:
            try:
                with urllib.request.urlopen(request, timeout=30) as response:
                    raw = response.read()
            except urllib.error.URLError as error:
                if not isinstance(error.reason, ssl.SSLCertVerificationError) or not shutil.which("curl"):
                    raise
                # Some Python builds lack a CA bundle; curl verifies against the system store.
                raw = subprocess.run(
                    ["curl", "-sS", "--fail", "-m", "30", "-A", USER_AGENT, "-H", "Content-Type: application/json",
                     "-H", "Referer: https://leetcode.com", "--data-binary", "@-", API],
                    input=body, capture_output=True, check=True).stdout
            payload = json.loads(raw)
            if payload.get("errors"):
                raise RuntimeError(payload["errors"])
            return payload["data"]
        except (urllib.error.URLError, TimeoutError, RuntimeError, subprocess.CalledProcessError,
                json.JSONDecodeError) as error:
            if attempt == retries - 1:
                raise SystemExit(f"LeetCode API request failed: {error}")
            time.sleep(delay)
            delay *= 2
    raise AssertionError("unreachable")


def progress() -> dict:
    data = load(PROGRESS, {})
    data.setdefault("schema_version", 1)
    data.setdefault("timezone", str(TZ))
    data["quota"] = QUOTA
    data["min_hard_share"] = MIN_HARD_SHARE
    data["quota_schedule"] = [{"from": start, "quota": quota, "min_hard_share": share}
                              for start, quota, share in QUOTA_SCHEDULE]
    data.setdefault("completed", {"cpp": {}, "python": {}})
    data.setdefault("migrated", {})
    data.setdefault("days", {})
    data.setdefault("git", {})
    data.setdefault("schedule", {})
    return data


def problems() -> dict:
    return load(PROBLEMS, {"source": "https://leetcode.com/graphql", "problems": {}})


def active_day() -> str:
    lock = load(LOCK, None)
    return lock["day"] if lock else today()


def quota_for(day: str) -> tuple[dict, float | None]:
    quota, share = QUOTA_SCHEDULE[0][1], QUOTA_SCHEDULE[0][2]
    for start, scheduled, scheduled_share in QUOTA_SCHEDULE:
        if day >= start:
            quota, share = scheduled, scheduled_share
    return json.loads(json.dumps(quota)), share


def day_record(data: dict, day: str) -> dict:
    record = data["days"].setdefault(day, {})
    quota, share = quota_for(day)
    record.setdefault("quota", quota)
    record.setdefault("min_hard_share", share)
    record.setdefault("status", "in_progress")
    record.setdefault("started_at", None)
    record.setdefault("finished_at", None)
    record.setdefault("plan", {"cpp": [], "python": []})
    record.setdefault("done", {lang: {"Medium": [], "Hard": []} for lang in QUOTA})
    record.setdefault("validation", {})
    record.setdefault("commits", [])
    record.setdefault("push", "pending")
    record.setdefault("blockers", [])
    return record


def remaining(record: dict) -> dict:
    return {lang: {d: max(0, need - len(record["done"][lang][d])) for d, need in quota.items()}
            for lang, quota in record["quota"].items()}


def hard_share(counts: dict) -> tuple[int, int]:
    """(hard, total) over a {lang: {difficulty: count or list}} mapping."""
    size = lambda v: v if isinstance(v, int) else len(v)
    hard = sum(size(by_difficulty.get("Hard", 0)) for by_difficulty in counts.values())
    total = sum(size(v) for by_difficulty in counts.values() for v in by_difficulty.values())
    return hard, total


def share_ok(record: dict, counts: dict | None = None) -> bool:
    share = record.get("min_hard_share")
    hard, total = hard_share(counts if counts is not None else record["done"])
    return share is None or total == 0 or hard >= share * total - 1e-9


def quota_met(record: dict) -> bool:
    met = all(v == 0 for lang in remaining(record).values() for v in lang.values())
    return met and share_ok(record)


def heartbeat() -> None:
    lock = load(LOCK, None)
    if lock:
        lock["heartbeat"] = now().isoformat()
        save(LOCK, lock)


def git_state() -> dict:
    _, branch = git("rev-parse", "--abbrev-ref", "HEAD")
    _, head = git("rev-parse", "--short", "HEAD")
    _, dirty = git("status", "--porcelain")
    code, counts = git("rev-list", "--left-right", "--count", "HEAD...@{upstream}")
    ahead, behind = (int(x) for x in counts.split()) if code == 0 else (None, None)
    return {"branch": branch, "head": head, "ahead": ahead, "behind": behind,
            "dirty_files": [line[3:] for line in dirty.splitlines()], "checked_at": now().isoformat()}


def identity_problems() -> list[str]:
    found = [f"environment variable {var} overrides the git identity" for var in IDENTITY_ENV if os.environ.get(var)]
    expected = f"{EXPECTED_IDENTITY['name']} <{EXPECTED_IDENTITY['email']}>"
    for role in ("AUTHOR", "COMMITTER"):
        _, ident = git("var", f"GIT_{role}_IDENT")
        actual = re.sub(r" \d+ [-+]\d{4}$", "", ident)
        if actual != expected:
            found.append(f"git {role.lower()} is '{actual}', expected '{expected}'")
    for key in ("user.name", "user.email"):
        if git("config", "--local", "--get", key)[0] != 0:
            found.append(f"{key} is not set in this repository's local config")
    _, username = git("config", "--get", "credential.https://github.com.username")
    if username != EXPECTED_IDENTITY["github"]:
        found.append(f"git credential username is '{username}', expected '{EXPECTED_IDENTITY['github']}'")
    proc = subprocess.run(["gh", "api", "user", "--jq", ".login"], capture_output=True, text=True)
    login = proc.stdout.strip()
    if proc.returncode != 0:
        found.append("could not verify the active GitHub CLI account (run 'gh auth status')")
    elif login != EXPECTED_IDENTITY["github"]:
        found.append(f"active GitHub CLI account is '{login}', expected '{EXPECTED_IDENTITY['github']}'")
    return found


def solution_path(lang: str, problem_id: int) -> Path | None:
    directory, suffix = DIRS[lang]
    matches = sorted((ROOT / directory).glob(f"{problem_id:04d}-*.{suffix}"))
    return matches[0] if matches else None


# ---------------------------------------------------------------- commands

def cmd_start(args) -> int:
    lock = load(LOCK, None)
    if lock and not args.force:
        age = now() - datetime.fromisoformat(lock["heartbeat"])
        if age < timedelta(minutes=LOCK_STALE_MINUTES):
            print(f"LOCKED: run for {lock['day']} active since {lock['started_at']} "
                  f"(heartbeat {int(age.total_seconds() // 60)} min ago on {lock['host']})")
            return 3
        print(f"Recovering stale lock from {lock['started_at']} (day {lock['day']})")

    day = today()
    data = progress()
    record = day_record(data, day)
    if record["status"] == "complete":
        LOCK.unlink(missing_ok=True)
        print(f"DAILY_COMPLETE: {day} finished at {record['finished_at']}")
        return 0
    if args.scheduled and record.get("scheduled_start"):
        # An automatic retry of an interrupted run must not start a second session's worth of work.
        print(f"ALREADY_RAN: scheduled run for {day} started at {record['scheduled_start']}; "
              "unfinished work waits for the next daily run or a manual resume")
        return 0

    problems_found = identity_problems()
    if problems_found:
        record["blockers"].append(f"{now().isoformat()} identity check failed: {'; '.join(problems_found)}")
        save(PROGRESS, data)
        print("IDENTITY_MISMATCH: " + "; ".join(problems_found))
        return 4

    stamp = now().isoformat()
    save(LOCK, {"day": day, "started_at": stamp, "heartbeat": stamp, "host": socket.gethostname()})
    record["started_at"] = record["started_at"] or stamp
    record.setdefault("runs", []).append(stamp)
    if args.scheduled:
        record["scheduled_start"] = stamp

    _, dirty = git("status", "--porcelain")
    git("fetch", "--quiet", "origin")
    code, out = git("pull", "--ff-only", "--quiet")
    if code != 0:
        record["blockers"].append(f"{stamp} git pull --ff-only failed: {out}")
        print(f"SYNC_FAILED: {out}")

    carried = carry_over(data, day)
    data["git"] = git_state()
    save(PROGRESS, data)
    print(f"STARTED: day {day}")
    if dirty:
        print("Uncommitted changes present before sync (verify and commit, do not discard):")
        print(dirty)
    if carried:
        print(f"Carried over unfinished plan items: {carried}")
    print(last_ci())
    print_status(data, day)
    return 0


def last_ci() -> str:
    proc = subprocess.run(["gh", "run", "list", "--repo", REPO, "--branch", "main", "--limit", "1",
                           "--json", "status,conclusion,headSha"], capture_output=True, text=True)
    runs = json.loads(proc.stdout or "[]") if proc.returncode == 0 else None
    if not runs:
        return "CI: unknown (could not read the latest run)"
    run = runs[0]
    return f"CI: {run['conclusion'] or run['status']} on {run['headSha'][:7]}"


def carry_over(data: dict, day: str) -> dict:
    carried = {}
    record = data["days"][day]
    for previous, old in sorted(data["days"].items()):
        if previous >= day or old.get("status") == "complete":
            continue
        if old.get("status") == "in_progress":
            old["status"] = "incomplete"
        for lang in record["plan"]:
            for pid in old.get("plan", {}).get(lang, []):
                if str(pid) not in data["completed"][lang] and pid not in record["plan"][lang]:
                    record["plan"][lang].append(pid)
                    carried.setdefault(lang, []).append(pid)
    return carried


def status_line(data: dict, day: str) -> str:
    record = day_record(data, day)
    parts = []
    for lang, quota in record["quota"].items():
        counts = ", ".join(f"{d[0]} {len(record['done'][lang][d])}/{n}" for d, n in quota.items())
        pending = [pid for pid in record["plan"][lang] if str(pid) not in data["completed"][lang]]
        parts.append(f"{lang} {counts}" + (f" pending {pending}" if pending else ""))
    hard, total = hard_share(record["done"])
    return f"{day} {record['status']}: " + "; ".join(parts) + f"; hard {hard}/{total}"


def print_status(data: dict, day: str) -> None:
    record = day_record(data, day)
    print(status_line(data, day))
    if record["blockers"]:
        print("  blockers:\n    " + "\n    ".join(record["blockers"]))


def cmd_status(args) -> int:
    heartbeat()
    data = progress()
    print_status(data, args.day or active_day())
    state = git_state()
    print(f"  git: {state['branch']}@{state['head']} ahead={state['ahead']} behind={state['behind']} "
          f"dirty={len(state['dirty_files'])}")
    return 0


QUESTION_QUERY = """
query q($slug: String!) {
  question(titleSlug: $slug) {
    questionFrontendId title titleSlug difficulty isPaidOnly categoryTitle
    topicTags { name slug } content exampleTestcases
    codeSnippets { langSlug code }
  }
}"""

LIST_QUERY = """
query l($skip: Int, $limit: Int) {
  questionList(categorySlug: "algorithms", skip: $skip, limit: $limit, filters: {}) {
    totalNum
    data { questionFrontendId title titleSlug difficulty isPaidOnly acRate topicTags { name slug } }
  }
}"""


def problem_list(refresh: bool = False) -> list[dict]:
    cache = load(CACHE, None)
    fresh = cache and cache.get("date") == today() and all("acRate" in q for q in cache["questions"][:1])
    if fresh and not refresh:
        return cache["questions"]
    questions, skip = [], 0
    while True:
        page = graphql(LIST_QUERY, {"skip": skip, "limit": 1000})["questionList"]
        questions += page["data"]
        skip += len(page["data"])
        if not page["data"] or skip >= page["totalNum"]:
            break
    save(CACHE, {"date": today(), "questions": questions})
    return questions


def resolve_slug(token: str) -> str:
    if not token.isdigit():
        return token
    known = problems()["problems"].get(str(int(token)))
    if known:
        return known["slug"]
    for question in problem_list():
        if question["questionFrontendId"] == str(int(token)):
            return question["titleSlug"]
    raise SystemExit(f"problem {token} not found")


def html_to_text(content: str) -> str:
    content = re.sub(r"<sup>(.*?)</sup>", r"^\1", content)
    content = re.sub(r"<li>", "- ", content)
    text = html.unescape(re.sub(r"<[^>]+>", "", content))
    return re.sub(r"\n\s*\n+", "\n", text).strip()


def cmd_fetch(args) -> int:
    heartbeat()
    store = problems()
    for token in args.problems:
        q = graphql(QUESTION_QUERY, {"slug": resolve_slug(token)})["question"]
        if q is None:
            print(f"{token}: not found")
            continue
        entry = {
            "id": int(q["questionFrontendId"]), "title": q["title"], "slug": q["titleSlug"],
            "difficulty": q["difficulty"], "paid_only": q["isPaidOnly"],
            "tags": [t["name"] for t in q["topicTags"]],
            "tag_slugs": [t["slug"] for t in q["topicTags"]],
            "url": f"https://leetcode.com/problems/{q['titleSlug']}/",
            "verified_at": now().isoformat(),
        }
        store["problems"][str(entry["id"])] = entry
        print(f"=== {entry['id']}. {entry['title']} [{entry['difficulty']}]"
              f"{' PREMIUM' if entry['paid_only'] else ''}  tags: {', '.join(entry['tags'])}")
        if q["isPaidOnly"] or not q["content"]:
            print("  content unavailable (premium); skip this problem")
            continue
        if args.full:
            snippets = {s["langSlug"]: s["code"] for s in q["codeSnippets"] or []}
            for lang in ("cpp", "python3"):
                print(f"--- {lang} interface\n{snippets.get(lang, '(none)')}")
            print(f"--- examples\n{q['exampleTestcases']}")
            print(f"--- statement\n{html_to_text(q['content'])}")
    store["problems"] = dict(sorted(store["problems"].items(), key=lambda kv: int(kv[0])))
    save(PROBLEMS, store)
    return 0


def groups_for(slugs: set[str]) -> list[str]:
    return [group for group, mapped in PRIORITY_GROUPS.items() if slugs & mapped]


def base_title(title: str) -> str:
    return re.sub(r"\s+(I{1,3}|IV|V|VI{0,3})$", "", title).lower()


def question_index(questions: list[dict]) -> dict[int, dict]:
    return {int(q["questionFrontendId"]): q for q in questions if q["questionFrontendId"].isdigit()}


def newest_cutoff(index: dict[int, dict]) -> int:
    ids = sorted(index)
    return ids[-NEWEST_EXCLUDED] if len(ids) >= NEWEST_EXCLUDED else 10**9


def tag_slugs(pid: int, store: dict, index: dict[int, dict]) -> set[str]:
    meta = store.get(str(pid))
    if meta and "tag_slugs" in meta:
        return set(meta["tag_slugs"])
    question = index.get(pid)
    return {t["slug"] for t in question["topicTags"]} if question else set()


def rank_candidates(index: dict[int, dict], difficulty: str, completed: set[int], planned: list[int],
                    store: dict, cutoff: int, avoid: set[int] = frozenset()) -> list[dict]:
    """Rank unsolved problems: no sequels or same-day near-duplicates, algorithmic over implementation-heavy,
    not already planned today in the other language, under-covered group, challenging first, then lower ID."""
    taken = set(completed) | set(planned)
    coverage = dict.fromkeys(PRIORITY_GROUPS, 0)
    titles = set()
    for pid in taken:
        for group in groups_for(tag_slugs(pid, store, index)):
            coverage[group] += 1
        title = (store.get(str(pid)) or index.get(pid) or {}).get("title")
        if title:
            titles.add(base_title(title))

    planned_tags = [tag_slugs(pid, store, index) for pid in planned]
    order = list(PRIORITY_GROUPS)
    ranked = []
    for pid, q in index.items():
        if q["difficulty"] != difficulty or q["isPaidOnly"] or pid in taken or pid >= cutoff:
            continue
        slugs = {t["slug"] for t in q["topicTags"]}
        groups = groups_for(slugs)
        if not groups or slugs & UNSUPPORTED_TAGS:
            continue
        primary = min(groups, key=lambda g: (coverage[g], order.index(g)))
        heavy = bool(slugs & IMPLEMENTATION_HEAVY_TAGS) or ("design" in slugs
                                                          and not set(groups) & ALGORITHMIC_DESIGN_GROUPS)
        challenging = q.get("acRate", 100.0) <= CHALLENGE_AC_RATE[difficulty]
        similar = base_title(q["title"]) in titles or any(
            len(slugs & other) >= SAME_DAY_SIMILARITY * len(slugs | other) for other in planned_tags if other)
        ranked.append({"key": (similar, heavy, pid in avoid, coverage[primary], not challenging, pid), "id": pid,
                       "slug": q["titleSlug"], "difficulty": difficulty, "primary": primary, "groups": groups,
                       "ac_rate": q.get("acRate"), "challenging": challenging, "heavy": heavy})
    ranked.sort(key=lambda c: c["key"])
    return ranked


def select(index: dict[int, dict], difficulty: str, count: int, completed: set[int], planned: list[int],
           store: dict, cutoff: int, avoid: set[int] = frozenset()) -> list[dict]:
    """Pick one at a time so each pick updates group coverage for the next."""
    chosen = []
    for _ in range(count):
        ranked = rank_candidates(index, difficulty, completed, planned + [c["id"] for c in chosen], store, cutoff,
                                 avoid)
        if not ranked:
            break
        chosen.append(ranked[0])
    return chosen


def build_proposal(data: dict, record: dict, index: dict[int, dict], store: dict) -> tuple[dict, list[str]]:
    cutoff = newest_cutoff(index)
    proposal, issues = {}, []
    totals = {lang: dict.fromkeys(DIFFICULTIES, 0) for lang in record["quota"]}
    for lang, quota in record["quota"].items():
        done_today = {pid for ids in record["done"][lang].values() for pid in ids}
        completed = {int(pid) for pid in data["completed"][lang]} | done_today
        planned = [pid for pid in record["plan"][lang] if pid not in completed]
        proposal[lang] = []
        for difficulty in ("Hard", "Medium"):
            done = len(record["done"][lang][difficulty])
            pending = [pid for pid in planned if (store.get(str(pid)) or index.get(pid) or {}).get("difficulty")
                       == difficulty]
            need = max(0, quota[difficulty] - done - len(pending))
            # Soft preference for different problems across languages on the same day.
            other_today = {pid for other, ids in record["plan"].items() if other != lang for pid in ids}
            other_today |= {item["id"] for other, items in proposal.items() if other != lang for item in items}
            picks = select(index, difficulty, need, completed, planned + [c["id"] for c in proposal[lang]],
                           store, cutoff, other_today)
            proposal[lang] += [{"id": pid, "difficulty": difficulty, "source": "pending plan"} for pid in pending]
            proposal[lang] += [{**c, "source": "new"} for c in picks]
            totals[lang][difficulty] = done + len(pending) + len(picks)
            if totals[lang][difficulty] < quota[difficulty]:
                issues.append(f"{lang} {difficulty}: only {totals[lang][difficulty]}/{quota[difficulty]} available")
    if not share_ok(record, totals):
        hard, total = hard_share(totals)
        issues.append(f"hard share {hard}/{total} below minimum {record['min_hard_share']:.1%}")
    return proposal, issues


def cmd_candidates(args) -> int:
    heartbeat()
    data = progress()
    record = day_record(data, active_day())
    store = problems()["problems"]
    index = question_index(problem_list(args.refresh))
    completed = {int(pid) for pid in data["completed"][args.lang]}
    other_today = {pid for lang, ids in record["plan"].items() if lang != args.lang for pid in ids}
    ranked = rank_candidates(index, args.difficulty, completed, record["plan"][args.lang], store,
                             newest_cutoff(index), other_today)
    picked, seen = [], set()
    for candidate in ranked:
        if len(picked) < args.count and candidate["primary"] not in seen:
            picked.append(candidate)
            seen.add(candidate["primary"])
    picked += [c for c in ranked if c not in picked][: args.count - len(picked)]

    print(f"{args.lang} {args.difficulty} candidates (sequel/implementation penalties, coverage, challenge, ID):")
    for c in picked:
        flags = ("challenging " if c["challenging"] else "") + ("implementation-heavy" if c["heavy"] else "")
        print(f"  {c['id']:>5}  {c['slug']:<55} ac={c['ac_rate']:.1f}%  primary={c['primary']}  {flags}")
    return 0


def official_issues(question: dict | None, difficulty: str) -> list[str]:
    """Problems with an official question record that make it unusable for both languages."""
    if question is None:
        return ["not found"]
    found = []
    if question["difficulty"] != difficulty:
        found.append(f"official difficulty is {question['difficulty']}")
    if question["isPaidOnly"] or not question.get("content"):
        found.append("premium or no statement")
    snippets = {s["langSlug"] for s in question.get("codeSnippets") or []}
    found += [f"no official {lang} interface" for lang in ("cpp", "python3") if lang not in snippets]
    if "Constraints" not in (question.get("content") or ""):
        found.append("no constraints section")
    return found


def pool_runway(data: dict, record: dict, index: dict[int, dict], store: dict) -> dict:
    cutoff = newest_cutoff(index)
    runway = {}
    for lang, quota in record["quota"].items():
        completed = {int(pid) for pid in data["completed"][lang]}
        for difficulty, need in quota.items():
            eligible = len(rank_candidates(index, difficulty, completed, [], store, cutoff))
            runway[(lang, difficulty)] = (eligible, eligible // need if need else None)
    return runway


def cmd_propose(args) -> int:
    heartbeat()
    data = progress()
    day = args.day or active_day()
    record = day_record(data, day)
    store = problems()["problems"]
    index = question_index(problem_list(args.refresh))
    proposal, issues = build_proposal(data, record, index, store)

    verified = {}
    if args.verify:
        for pid in sorted({item["id"] for items in proposal.values() for item in items}):
            question = graphql(QUESTION_QUERY, {"slug": index[pid]["titleSlug"]})["question"]
            verified[pid] = question
            time.sleep(0.5)

    hard, total = hard_share({lang: {d: sum(1 for i in items if i["difficulty"] == d) for d in DIFFICULTIES}
                              for lang, items in proposal.items()})
    print(f"Proposal for {day}: quota {json.dumps(record['quota'])}, planned Hard {hard}/{total}, "
          f"min hard share {record.get('min_hard_share') or 0:.1%}")
    for lang, items in proposal.items():
        for item in items:
            detail = f"primary={item['primary']} ac={item['ac_rate']:.1f}%" if item["source"] == "new" else item["source"]
            if args.verify:
                problems_found = official_issues(verified[item["id"]], item["difficulty"])
                detail += "  official: " + ("; ".join(problems_found) if problems_found else "ok")
                issues += [f"{lang} {item['id']}: {p}" for p in problems_found]
            print(f"  {lang:<6} {item['difficulty']:<6} {item['id']:>5}  {item.get('slug', ''):<45} {detail}")

    print("Eligible pool after completed work (days of runway at this quota):")
    for (lang, difficulty), (eligible, days) in pool_runway(data, record, index, store).items():
        print(f"  {lang:<6} {difficulty:<6} {eligible:>5} eligible, ~{days} days")
    if issues:
        print("PROPOSAL_INCOMPLETE: " + "; ".join(issues))
        return 2
    verified_note = "official metadata verified" if args.verify else "verify each with 'fetch --full <id>'"
    print(f"PROPOSAL_OK: {verified_note} before 'plan'")
    return 0


def cmd_plan(args) -> int:
    heartbeat()
    data = progress()
    record = day_record(data, active_day())
    store = problems()["problems"]
    for pid in args.ids:
        meta = store.get(str(pid))
        if meta is None:
            print(f"{pid}: run 'fetch {pid}' first")
            return 1
        if meta["difficulty"] not in ("Medium", "Hard") or meta["paid_only"]:
            print(f"{pid}: rejected ({meta['difficulty']}, paid_only={meta['paid_only']})")
            return 1
        if str(pid) in data["completed"][args.lang]:
            print(f"{pid}: already completed in {args.lang}")
            return 1
        planned_same = [p for p in record["plan"][args.lang] if str(p) not in data["completed"][args.lang]
                        and store.get(str(p), {}).get("difficulty") == meta["difficulty"]]
        need = remaining(record)[args.lang][meta["difficulty"]]
        if pid not in record["plan"][args.lang] and len(planned_same) >= need:
            print(f"warning: {args.lang} {meta['difficulty']} plan already covers the remaining quota ({need})")
        if pid not in record["plan"][args.lang]:
            record["plan"][args.lang].append(pid)
    save(PROGRESS, data)
    print_status(data, active_day())
    return 0


def cmd_record(args) -> int:
    heartbeat()
    data = progress()
    day = active_day()
    record = day_record(data, day)
    store = problems()["problems"]
    meta = store.get(str(args.id))
    path = solution_path(args.lang, args.id)
    if meta is None or path is None:
        print(f"{args.id}: missing metadata or solution file")
        return 1
    if str(args.id) in data["completed"][args.lang] and not args.revalidate:
        print(f"{args.id}: already recorded for {args.lang}")
        return 0

    cmd = [sys.executable, str(ROOT / "scripts" / "validate.py"), "--lang", args.lang, "--ids", str(args.id)]
    proc = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if proc.returncode != 0:
        print(proc.stdout.strip())
    stamp = now().isoformat()
    key = f"{args.lang}:{args.id}"
    if proc.returncode != 0:
        record["validation"][key] = {"status": "failed", "at": stamp}
        save(PROGRESS, data)
        print(proc.stderr.strip())
        return 1

    topic = ""
    for line in path.read_text().splitlines()[:3]:
        if "Topic:" in line:
            topic = line.split("Topic:", 1)[1].strip()
    summary = proc.stdout.strip().splitlines()[0] if proc.stdout.strip() else ""
    record["validation"][key] = {"status": "passed", "at": stamp, "summary": summary}
    data["completed"][args.lang][str(args.id)] = {
        "slug": meta["slug"], "difficulty": meta["difficulty"], "topic": topic,
        "file": path.relative_to(ROOT).as_posix(), "date": day, "verified_at": stamp,
    }
    data["completed"][args.lang] = dict(sorted(data["completed"][args.lang].items(), key=lambda kv: int(kv[0])))
    bucket = record["done"][args.lang][meta["difficulty"]]
    if args.id not in bucket:
        bucket.append(args.id)
    if args.id not in record["plan"][args.lang]:
        record["plan"][args.lang].append(args.id)
    save(PROGRESS, data)
    print(f"CHECKPOINT: {args.lang} {args.id} ({meta['difficulty']}) | {(summary.split(None, 3) or [''])[-1]}")
    print(status_line(data, day))
    return 0


def cmd_blocker(args) -> int:
    data = progress()
    day_record(data, active_day())["blockers"].append(f"{now().isoformat()} {args.text}")
    save(PROGRESS, data)
    return 0


def cmd_finish(args) -> int:
    data = progress()
    day = active_day()
    record = day_record(data, day)
    since = record["started_at"] or f"{day}T00:00:00"
    _, log = git("log", f"--since={since}", "--format=%h %s")
    record["commits"] = [line for line in reversed(log.splitlines()) if line]
    data["git"] = git_state()
    failures = validate_day(record) if quota_met(record) else []
    if failures:
        print("VALIDATION_FAILED: fix these before finishing\n" + "\n".join(failures))
        return 1
    if quota_met(record):
        record["status"] = "complete"
        record["finished_at"] = now().isoformat()
        print(f"DAILY_COMPLETE: {day}")
    else:
        record["status"] = "incomplete" if args.give_up else "in_progress"
        hard, total = hard_share(record["done"])
        print(f"QUOTA_NOT_MET: remaining {json.dumps(remaining(record))}, hard share {hard}/{total}")
    save(PROGRESS, data)
    if record["status"] != "in_progress" or args.give_up:
        LOCK.unlink(missing_ok=True)
    return 0 if record["status"] == "complete" else 2


def validate_day(record: dict) -> list[str]:
    """Re-validate the day's solutions, which catches edits made after their checkpoint."""
    failures = []
    for lang, by_difficulty in record["done"].items():
        ids = sorted({pid for bucket in by_difficulty.values() for pid in bucket})
        if not ids:
            continue
        proc = subprocess.run([sys.executable, str(ROOT / "scripts" / "validate.py"), "--quiet", "--lang", lang,
                               "--ids", ",".join(map(str, ids))], cwd=ROOT, capture_output=True, text=True)
        if proc.returncode != 0:
            failures.append(proc.stdout.strip())
    return failures


def cmd_report(args) -> int:
    data = progress()
    day = args.day or active_day()
    record = day_record(data, day)
    state = git_state()
    print(f"Daily report {day}")
    for lang, label in (("cpp", "C++"), ("python", "Python")):
        for difficulty, need in record["quota"][lang].items():
            print(f"- {label} {difficulty}: {len(record['done'][lang][difficulty])} / {need}")
    hard, total = hard_share(record["done"])
    minimum = record.get("min_hard_share")
    print(f"- Hard share: {hard}/{total}" + (f" = {hard / total:.1%}" if total else "")
          + (f" (minimum {minimum:.1%})" if minimum is not None else " (no minimum for this day)"))
    passed = sum(1 for v in record["validation"].values() if v["status"] == "passed")
    failed = [k for k, v in record["validation"].items() if v["status"] != "passed"]
    total = sum(len(ids) for lang in record["done"].values() for ids in lang.values())
    print(f"- Validation: {passed} passed, {len(failed)} failed{(' ' + str(failed)) if failed else ''}")
    print(f"- Total verified implementations: {total}")
    print(f"- Commits: {', '.join(c.split()[0] for c in record['commits']) or 'none'}")
    if state["ahead"] is None:
        push = "no upstream"
    elif state["ahead"] == 0:
        push = f"pushed (origin/{state['branch']} at {state['head']})"
    else:
        push = f"not pushed ({state['ahead']} local commits ahead)"
    print(f"- Push status: {push}")
    print(f"- Blockers: {'; '.join(record['blockers']) or 'none'}")
    return 0


def daily_cron(minute_of_day: int) -> dict:
    hour, minute = divmod(minute_of_day, 60)
    return {"start": f"{hour:02d}:{minute:02d}", "cron": f"{minute} {hour} * * *"}


def cmd_schedule(args) -> int:
    minute_of_day = random.SystemRandom().randrange(*START_WINDOW)
    data = progress()
    data["schedule"] = {**daily_cron(minute_of_day), "chosen_at": now().isoformat(),
                        "for_day": (now().date() + timedelta(days=1)).isoformat()}
    save(PROGRESS, data)
    print(json.dumps(data["schedule"]))
    return 0


def cmd_identity(args) -> int:
    found = identity_problems()
    if args.commit:
        proc = subprocess.run(["gh", "api", f"repos/{REPO}/commits/{args.commit}", "--jq",
                               '[.author.login // "none", .committer.login // "none"] | join(" ")'],
                              capture_output=True, text=True)
        logins = proc.stdout.split()
        if proc.returncode != 0 or len(logins) != 2:
            found.append(f"could not read GitHub attribution of {args.commit}")
        elif set(logins) != {EXPECTED_IDENTITY["github"]}:
            found.append(f"GitHub links {args.commit} to author={logins[0]}, committer={logins[1]}")
    if found:
        print("IDENTITY_MISMATCH: " + "; ".join(found))
        return 4
    suffix = f"; {args.commit} attributed to {EXPECTED_IDENTITY['github']}" if args.commit else ""
    print(f"IDENTITY_OK: {EXPECTED_IDENTITY['name']} <{EXPECTED_IDENTITY['email']}>, "
          f"GitHub {EXPECTED_IDENTITY['github']}{suffix}")
    return 0


def cmd_release(args) -> int:
    LOCK.unlink(missing_ok=True)
    print("lock released")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)

    p = sub.add_parser("start", help="acquire the lock, sync, and open the day's record")
    p.add_argument("--force", action="store_true", help="ignore an active lock")
    p.add_argument("--scheduled", action="store_true", help="scheduled run: start at most once per day")
    p.set_defaults(func=cmd_start)

    p = sub.add_parser("status")
    p.add_argument("--day")
    p.set_defaults(func=cmd_status)

    p = sub.add_parser("propose", help="propose a full plan that meets the remaining quota and hard share")
    p.add_argument("--day", help="preview another day's quota (nothing is saved)")
    p.add_argument("--refresh", action="store_true")
    p.add_argument("--verify", action="store_true", help="check each pick against its official problem page")
    p.set_defaults(func=cmd_propose)

    p = sub.add_parser("candidates", help="rank unsolved problems for one language and difficulty")
    p.add_argument("--lang", choices=QUOTA, required=True)
    p.add_argument("--difficulty", choices=["Medium", "Hard"], required=True)
    p.add_argument("--count", type=int, default=10)
    p.add_argument("--refresh", action="store_true")
    p.set_defaults(func=cmd_candidates)

    p = sub.add_parser("fetch", help="store official metadata; --full prints interface and statement")
    p.add_argument("problems", nargs="+", help="problem IDs or slugs")
    p.add_argument("--full", action="store_true")
    p.set_defaults(func=cmd_fetch)

    p = sub.add_parser("plan")
    p.add_argument("--lang", choices=QUOTA, required=True)
    p.add_argument("ids", nargs="+", type=int)
    p.set_defaults(func=cmd_plan)

    p = sub.add_parser("record", help="validate one solution and checkpoint it")
    p.add_argument("--lang", choices=QUOTA, required=True)
    p.add_argument("id", type=int)
    p.add_argument("--revalidate", action="store_true")
    p.set_defaults(func=cmd_record)

    p = sub.add_parser("blocker")
    p.add_argument("text")
    p.set_defaults(func=cmd_blocker)

    p = sub.add_parser("finish")
    p.add_argument("--give-up", action="store_true", help="close the day as incomplete")
    p.set_defaults(func=cmd_finish)

    p = sub.add_parser("report")
    p.add_argument("--day")
    p.set_defaults(func=cmd_report)

    sub.add_parser("schedule", help="choose a random 05:00-10:00 start for the next daily run").set_defaults(
        func=cmd_schedule)
    p = sub.add_parser("identity", help="verify git author/committer and GitHub account")
    p.add_argument("--commit", help="also verify GitHub attribution of a pushed commit")
    p.set_defaults(func=cmd_identity)
    sub.add_parser("release").set_defaults(func=cmd_release)

    args = parser.parse_args()
    return args.func(args)


if __name__ == "__main__":
    sys.exit(main())
