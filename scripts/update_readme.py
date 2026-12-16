#!/usr/bin/env python3
"""Generate README.md from solution headers and metadata/problems.json."""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from daily_runner import MIN_HARD_SHARE, QUOTA  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
README = ROOT / "README.md"
PROBLEMS = ROOT / "metadata" / "problems.json"
REPO = "samsonliu11/LeetCodePractice"
NAME_RE = re.compile(r"^(\d{4})-([a-z0-9-]+)\.(cpp|py)$")
LANGS = {"cpp": ("C++", "//", "C++"), "python": ("Python", "#", "Python")}


def parse_header(path: Path, marker: str) -> dict[str, str]:
    header = {}
    for line in path.read_text().splitlines()[:3]:
        match = re.match(rf"^{re.escape(marker)} (Time|Space|Topic):\s+(.+?)\s*$", line)
        if match:
            header[match.group(1)] = match.group(2)
    return header


def collect(tracked_only: bool = False) -> dict[int, dict]:
    problems = json.loads(PROBLEMS.read_text())["problems"]
    tracked = set(subprocess.run(["git", "ls-files", "C++", "Python"], cwd=ROOT, capture_output=True, text=True,
                                 check=True).stdout.split()) if tracked_only else None
    entries: dict[int, dict] = {}
    for lang, (directory, marker, _) in LANGS.items():
        for path in sorted((ROOT / directory).glob("*")):
            match = NAME_RE.match(path.name)
            if not match or (tracked is not None and path.relative_to(ROOT).as_posix() not in tracked):
                continue
            problem_id = int(match.group(1))
            meta = problems[str(problem_id)]
            entry = entries.setdefault(problem_id, {"meta": meta, "solutions": {}})
            entry["solutions"][lang] = {"path": path.relative_to(ROOT).as_posix(),
                                        **parse_header(path, marker)}
    return dict(sorted(entries.items()))


def complexity(solutions: dict, key: str) -> str:
    values = {lang: s.get(key, "") for lang, s in solutions.items()}
    if len(set(values.values())) == 1:
        return f"_{next(iter(values.values()))}_"
    return "<br>".join(f"{LANGS[lang][2]}: _{value}_" for lang, value in values.items())


def render(entries: dict[int, dict]) -> str:
    counts = defaultdict(int)
    categories: dict[str, set[int]] = defaultdict(set)
    for problem_id, entry in entries.items():
        difficulty = entry["meta"]["difficulty"]
        counts[("unique", difficulty)] += 1
        for lang, solution in entry["solutions"].items():
            counts[(lang, difficulty)] += 1
            for topic in solution.get("Topic", "").split(","):
                if topic.strip():
                    categories[topic.strip()].add(problem_id)

    def row(label: str, key: str) -> str:
        medium, hard = counts[(key, "Medium")], counts[(key, "Hard")]
        share = f"{hard / (medium + hard):.1%}" if medium + hard else "-"
        return f"| {label} | {medium} | {hard} | {medium + hard} | {share} |"

    target = ", ".join(f"{LANGS[lang][2]} {q['Medium']} Medium + {q['Hard']} Hard" for lang, q in QUOTA.items())
    daily_total = sum(sum(q.values()) for q in QUOTA.values())

    lines = [
        "# LeetCodePractice",
        "",
        f"[![CI](https://github.com/{REPO}/actions/workflows/ci.yml/badge.svg?branch=main)]"
        f"(https://github.com/{REPO}/actions/workflows/ci.yml)",
        "![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)",
        "![Python 3](https://img.shields.io/badge/Python-3-blue.svg)",
        f"![Problems](https://img.shields.io/badge/problems-{len(entries)}-orange.svg)",
        "",
        "C++17 and Python 3 solutions to LeetCode Medium and Hard problems. Every solution states its",
        "time and space complexity and is checked locally against the official examples, edge cases,",
        "and randomized differential tests against a brute-force reference.",
        "",
        "## Statistics",
        "",
        "| | Medium | Hard | Total | Hard share |",
        "|---|---:|---:|---:|---:|",
        row("Unique problems", "unique"),
        row("C++ solutions", "cpp"),
        row("Python solutions", "python"),
        "",
        f"Daily target: {target} ({daily_total} solutions, at least {MIN_HARD_SHARE:.1%} Hard).",
        "",
        "## Categories",
        "",
        "| Category | Problems | IDs |",
        "|---|---:|---|",
    ]
    for category in sorted(categories, key=lambda c: (-len(categories[c]), c)):
        ids = ", ".join(
            f"[{i}](https://leetcode.com/problems/{entries[i]['meta']['slug']}/)"
            for i in sorted(categories[category])
        )
        lines.append(f"| {category} | {len(categories[category])} | {ids} |")

    lines += [
        "",
        "## Solutions",
        "",
        "| # | Title | C++ | Python | Time | Space | Difficulty |",
        "|---|---|---|---|---|---|---|",
    ]
    for problem_id, entry in entries.items():
        meta, solutions = entry["meta"], entry["solutions"]
        cells = [
            f"[{LANGS[lang][2]}](./{solutions[lang]['path']})" if lang in solutions else ""
            for lang in LANGS
        ]
        lines.append(
            f"| {problem_id:04d} | [{meta['title']}](https://leetcode.com/problems/{meta['slug']}/) | "
            f"{cells[0]} | {cells[1]} | {complexity(solutions, 'Time')} | "
            f"{complexity(solutions, 'Space')} | {meta['difficulty']} |"
        )

    lines += [
        "",
        "## Layout",
        "",
        "```",
        "C++/        XXXX-problem-slug.cpp   submission-ready C++17 solutions",
        "Python/     XXXX-problem-slug.py    submission-ready Python 3 solutions",
        "tests/      per-solution tests (examples, edge cases, randomized differential checks)",
        "practice/   exercises that are not LeetCode problems",
        "metadata/   official problem metadata and progress checkpoints",
        "scripts/    validation, README generation, daily workflow",
        "```",
        "",
        "## Validation",
        "",
        "```bash",
        "python3 scripts/validate.py              # all solutions, including ASan/UBSan builds",
        "python3 scripts/validate.py --ids 5,23   # selected problems",
        "python3 scripts/update_readme.py         # regenerate this file",
        "```",
        "",
        "C++ is compiled with `-std=c++17 -O2 -Wall -Wextra`; any warning fails validation.",
        "Passing local validation does not imply an official LeetCode verdict.",
        "",
    ]
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="fail if README.md is out of date")
    parser.add_argument("--tracked", action="store_true",
                        help="index only solutions staged or committed in git (for batch commits)")
    args = parser.parse_args()
    content = render(collect(args.tracked))
    if args.check:
        if not README.exists() or README.read_text() != content:
            print("README.md is out of date; run scripts/update_readme.py", file=sys.stderr)
            return 1
        print("README.md is up to date")
        return 0
    README.write_text(content)
    print(f"README.md updated ({len(collect(args.tracked))} problems)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
