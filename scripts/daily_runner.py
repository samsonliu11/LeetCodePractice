#!/usr/bin/env python3
"""Daily workflow: locking, git sync, problem selection, checkpoints, and reports.

Typical run:
    daily_runner.py start                       # lock, sync, open today's record
    daily_runner.py candidates --lang cpp --difficulty Medium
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
QUOTA = {"cpp": {"Medium": 5, "Hard": 2}, "python": {"Medium": 3, "Hard": 2}}
DIRS = {"cpp": ("C++", "cpp"), "python": ("Python", "py")}
LOCK_STALE_MINUTES = 90
NEWEST_EXCLUDED = 8
RECOVERY_HOURS = (13, 19)
API = "https://leetcode.com/graphql"
USER_AGENT = "Mozilla/5.0 (compatible; leetcode-practice-runner/1.0)"
REPO = "samsonliu11/LeetCodePractice"
EXPECTED_IDENTITY = {"name": "Samson Liu", "email": "242548413+samsonliu11@users.noreply.github.com",
                     "github": "samsonliu11"}
IDENTITY_ENV = ("GIT_AUTHOR_NAME", "GIT_AUTHOR_EMAIL", "GIT_COMMITTER_NAME", "GIT_COMMITTER_EMAIL", "EMAIL")

# Priority categories and the LeetCode tags that map to them.
CATEGORY_TAGS = {
    "Dynamic Programming": {"dynamic-programming", "memoization"},
    "Graph Algorithms": {"graph", "topological-sort", "eulerian-circuit", "strongly-connected-component",
                         "biconnected-component", "minimum-spanning-tree"},
    "Trees and Binary Search Trees": {"tree", "binary-tree", "binary-search-tree"},
    "Greedy": {"greedy"},
    "Backtracking": {"backtracking"},
    "Binary Search": {"binary-search"},
    "Heap and Priority Queue": {"heap-priority-queue"},
    "Union Find": {"union-find"},
    "Monotonic Stack": {"monotonic-stack", "monotonic-queue"},
    "Segment Tree": {"segment-tree"},
    "Fenwick Tree": {"binary-indexed-tree"},
    "Trie": {"trie"},
    "Bit Manipulation": {"bit-manipulation", "bitmask"},
    "Shortest Path": {"shortest-path"},
    "Advanced String Algorithms": {"string-matching", "rolling-hash", "suffix-array", "hash-function", "manacher"},
}
UNSUPPORTED_TAGS = {"interactive", "concurrency", "database", "shell"}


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
    data.setdefault("quota", QUOTA)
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


def day_record(data: dict, day: str) -> dict:
    record = data["days"].setdefault(day, {})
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
            for lang, quota in QUOTA.items()}


def quota_met(record: dict) -> bool:
    return all(v == 0 for lang in remaining(record).values() for v in lang.values())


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
    print_status(data, day)
    return 0


def carry_over(data: dict, day: str) -> dict:
    carried = {}
    record = data["days"][day]
    for previous, old in sorted(data["days"].items()):
        if previous >= day or old.get("status") == "complete":
            continue
        if old.get("status") == "in_progress":
            old["status"] = "incomplete"
        for lang in QUOTA:
            for pid in old.get("plan", {}).get(lang, []):
                if str(pid) not in data["completed"][lang] and pid not in record["plan"][lang]:
                    record["plan"][lang].append(pid)
                    carried.setdefault(lang, []).append(pid)
    return carried


def print_status(data: dict, day: str) -> None:
    record = day_record(data, day)
    need = remaining(record)
    print(f"Day {day}: status={record['status']}")
    for lang, quota in QUOTA.items():
        parts = [f"{d} {len(record['done'][lang][d])}/{n}" for d, n in quota.items()]
        pending = [pid for pid in record["plan"][lang] if str(pid) not in data["completed"][lang]]
        print(f"  {lang:<6} {', '.join(parts)}  pending plan: {pending or '-'}")
    print(f"  remaining: {json.dumps(need)}")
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
    data { questionFrontendId title titleSlug difficulty isPaidOnly topicTags { name slug } }
  }
}"""


def problem_list(refresh: bool = False) -> list[dict]:
    cache = load(CACHE, None)
    if cache and not refresh and cache.get("date") == today():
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


def categories_for(tags: list[dict]) -> list[str]:
    slugs = {t["slug"] for t in tags}
    return [c for c, mapped in CATEGORY_TAGS.items() if slugs & mapped]


def base_title(title: str) -> str:
    return re.sub(r"\s+(I{1,3}|IV|V|VI{0,3})$", "", title).lower()


def cmd_candidates(args) -> int:
    heartbeat()
    data = progress()
    record = day_record(data, active_day())
    store = problems()["problems"]
    questions = problem_list(args.refresh)
    newest = sorted(int(q["questionFrontendId"]) for q in questions if q["questionFrontendId"].isdigit())
    cutoff = newest[-NEWEST_EXCLUDED] if len(newest) >= NEWEST_EXCLUDED else 10**9

    done = data["completed"][args.lang]
    taken = set(done) | {str(p) for p in record["plan"][args.lang]}
    coverage = {c: 0 for c in CATEGORY_TAGS}
    titles = set()
    for pid in taken:
        meta = store.get(pid)
        if not meta:
            continue
        titles.add(base_title(meta["title"]))
        topic = done.get(pid, {}).get("topic")
        for category in ([topic] if topic in coverage else []):
            coverage[category] += 1
    for pid in record["plan"][args.lang]:
        meta = store.get(str(pid))
        if meta and str(pid) not in done:
            for category in categories_for([{"slug": t} for t in meta.get("tag_slugs", [])]):
                coverage[category] += 1

    scored = []
    for q in questions:
        if not q["questionFrontendId"].isdigit():
            continue
        pid = int(q["questionFrontendId"])
        if (q["difficulty"] != args.difficulty or q["isPaidOnly"] or str(pid) in taken or pid >= cutoff
                or {t["slug"] for t in q["topicTags"]} & UNSUPPORTED_TAGS):
            continue
        cats = categories_for(q["topicTags"])
        if not cats:
            continue
        primary = min(cats, key=lambda c: coverage[c])
        similar = base_title(q["title"]) in titles
        scored.append(((similar, coverage[primary], pid), pid, q, primary, cats))

    scored.sort(key=lambda item: item[0])
    picked, seen = [], set()
    for item in scored:
        if item[3] not in seen:
            picked.append(item)
            seen.add(item[3])
        if len(picked) == args.count:
            break
    for item in scored:
        if len(picked) >= args.count:
            break
        if item not in picked:
            picked.append(item)

    print(f"{args.lang} {args.difficulty} candidates (coverage-balanced, lower IDs first):")
    for _, pid, q, primary, cats in picked:
        print(f"  {pid:>5}  {q['titleSlug']:<55} primary={primary}  all={', '.join(cats)}")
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
    print(f"CHECKPOINT: {args.lang} {args.id} ({meta['difficulty']}) recorded for {day}")
    print_status(data, day)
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
    if quota_met(record):
        record["status"] = "complete"
        record["finished_at"] = now().isoformat()
        print(f"DAILY_COMPLETE: {day}")
    else:
        record["status"] = "incomplete" if args.give_up else "in_progress"
        print(f"QUOTA_NOT_MET: remaining {json.dumps(remaining(record))}")
    save(PROGRESS, data)
    if record["status"] != "in_progress" or args.give_up:
        LOCK.unlink(missing_ok=True)
    return 0 if record["status"] == "complete" else 2


def cmd_report(args) -> int:
    data = progress()
    day = args.day or active_day()
    record = day_record(data, day)
    state = git_state()
    print(f"Daily report {day}")
    for lang, label in (("cpp", "C++"), ("python", "Python")):
        for difficulty, need in QUOTA[lang].items():
            print(f"- {label} {difficulty}: {len(record['done'][lang][difficulty])} / {need}")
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


def cmd_schedule(args) -> int:
    rng = random.SystemRandom()
    # The scheduler may add up to ~15 minutes of dispatch delay; keep the start before 10:00.
    minute_of_day = rng.randrange(5 * 60, 9 * 60 + 45)
    hour, minute = divmod(minute_of_day, 60)
    hours = ",".join(str(h) for h in sorted({hour, *RECOVERY_HOURS}))
    cron = f"{minute} {hours} * * *"
    data = progress()
    data["schedule"] = {"start": f"{hour:02d}:{minute:02d}", "recovery_hours": list(RECOVERY_HOURS),
                        "cron": cron, "chosen_at": now().isoformat(),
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
    p.set_defaults(func=cmd_start)

    p = sub.add_parser("status")
    p.add_argument("--day")
    p.set_defaults(func=cmd_status)

    p = sub.add_parser("candidates", help="suggest unsolved problems with balanced topic coverage")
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

    sub.add_parser("schedule", help="choose a random 05:00-10:00 start for the next run").set_defaults(
        func=cmd_schedule)
    p = sub.add_parser("identity", help="verify git author/committer and GitHub account")
    p.add_argument("--commit", help="also verify GitHub attribution of a pushed commit")
    p.set_defaults(func=cmd_identity)
    sub.add_parser("release").set_defaults(func=cmd_release)

    args = parser.parse_args()
    return args.func(args)


if __name__ == "__main__":
    sys.exit(main())
