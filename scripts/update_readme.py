#!/usr/bin/env python3
"""Generate README.md from solution headers and metadata/problems.json."""

from __future__ import annotations

import argparse
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
README = ROOT / "README.md"
PROBLEMS = ROOT / "metadata" / "problems.json"
REPO = "samsonliu11/LeetCodePractice"
NAME_RE = re.compile(r"^(\d{4})-([a-z0-9-]+)\.(cpp|py|ts|go)$")
LANGS = {
    "cpp": ("C++", "//", "C++"),
    "python": ("Python", "#", "Python"),
    "typescript": ("TypeScript", "//", "TypeScript"),
    "go": ("Go", "//", "Go"),
}


def parse_header(path: Path, marker: str) -> dict[str, str]:
    header = {}
    for line in path.read_text().splitlines()[:3]:
        match = re.match(rf"^{re.escape(marker)} (Time|Space|Topic):\s+(.+?)\s*$", line)
        if match:
            header[match.group(1)] = match.group(2)
    return header


def collect() -> dict[int, dict]:
    problems = json.loads(PROBLEMS.read_text())["problems"]
    entries: dict[int, dict] = {}
    for lang, (directory, marker, _) in LANGS.items():
        for path in sorted((ROOT / directory).glob("*")):
            match = NAME_RE.match(path.name)
            if not match:
                continue
            problem_id = int(match.group(1))
            meta = problems.get(str(problem_id))
            if meta is None:
                sys.exit(f"{path.name}: add problem {problem_id} to metadata/problems.json")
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

    lines = [
        "# LeetCodePractice",
        "",
        f"[![CI](https://github.com/{REPO}/actions/workflows/ci.yml/badge.svg?branch=main)]"
        f"(https://github.com/{REPO}/actions/workflows/ci.yml)",
        "![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)",
        "![Python 3](https://img.shields.io/badge/Python-3-blue.svg)",
        "![TypeScript](https://img.shields.io/badge/TypeScript-7-blue.svg)",
        "![Go](https://img.shields.io/badge/Go-1.27-blue.svg)",
        f"![Problems](https://img.shields.io/badge/problems-{len(entries)}-orange.svg)",
        "",
        "C++17, Python 3, TypeScript and Go solutions to LeetCode Medium and Hard problems. Every solution",
        "states its time and space complexity and is checked locally against the official examples and edge",
        "cases, with randomized differential tests against a brute-force reference where applicable.",
        "",
        "## Statistics",
        "",
        "| | Medium | Hard | Total | Hard share |",
        "|---|---:|---:|---:|---:|",
        row("Unique problems", "unique"),
        *(row(f"{label} solutions", lang) for lang, (_, _, label) in LANGS.items()),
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
        f"| # | Title | {' | '.join(label for _, _, label in LANGS.values())} | Time | Space | Difficulty |",
        "|---" * (5 + len(LANGS)) + "|",
    ]
    for problem_id, entry in entries.items():
        meta, solutions = entry["meta"], entry["solutions"]
        cells = [
            f"[{LANGS[lang][2]}](./{solutions[lang]['path']})" if lang in solutions else ""
            for lang in LANGS
        ]
        lines.append(
            f"| {problem_id:04d} | [{meta['title']}](https://leetcode.com/problems/{meta['slug']}/) | "
            f"{' | '.join(cells)} | {complexity(solutions, 'Time')} | "
            f"{complexity(solutions, 'Space')} | {meta['difficulty']} |"
        )

    lines += [
        "",
        "## Practice",
        "",
        "Exercises that do not correspond to an official LeetCode problem; excluded from the statistics.",
        "",
        "| Problem | Solution |",
        "|---|---|",
        "| Coding Interviews 1: Assignment Operator Functions | [C++](./C++/Q1MyString.cpp) |",
        "",
        "Add an assignment operator function to the following type.",
        "",
        "```cpp",
        "class CMyString",
        "{",
        "public:",
        "  CMyString(char* pData = nullptr);",
        "  CMyString(const CMyString& str);",
        "  ~CMyString(void);",
        "",
        "private:",
        "  char* m_pData;",
        "};",
        "```",
        "",
        "## Layout",
        "",
        "```",
        "C++/        XXXX-problem-slug.cpp   submission-ready C++17 solutions",
        "Python/     XXXX-problem-slug.py    submission-ready Python 3 solutions",
        "TypeScript/ XXXX-problem-slug.ts    submission-ready TypeScript solutions",
        "Go/         XXXX-problem-slug.go    submission-ready Go solutions",
        "tests/      per-solution tests (examples, edge cases, randomized differential checks)",
        "metadata/   official problem titles, slugs, and difficulties",
        "scripts/    validation and README generation",
        "```",
        "",
        "## Validation",
        "",
        "```bash",
        "npm ci                               # TypeScript compiler, needs the Node.js version in package.json",
        "python3 scripts/validate.py          # all solutions, including sanitizer builds",
        "python3 scripts/validate.py 4 23     # selected problems",
        "python3 scripts/update_readme.py     # regenerate this file",
        "```",
        "",
        "C++ is compiled with `-std=c++17 -O2 -Wall -Wextra`; any warning fails validation.",
        "Tests also run under ASan and UBSan, plus ThreadSanitizer for concurrency problems.",
        "TypeScript is compiled in strict mode and tested with the Node.js test runner.",
        "Go is checked with `gofmt` and `go vet`, and each solution is tested as its own package with Go 1.27.",
        "Passing local validation does not imply an official LeetCode verdict.",
        "",
        "The numbered solutions, tests, scripts, and CI workflow were written with AI assistance.",
        "",
    ]
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="fail if README.md is out of date")
    args = parser.parse_args()
    entries = collect()
    content = render(entries)
    if args.check:
        if not README.exists() or README.read_text() != content:
            print("README.md is out of date; run scripts/update_readme.py", file=sys.stderr)
            return 1
        print("README.md is up to date")
        return 0
    README.write_text(content)
    print(f"README.md updated ({len(entries)} problems)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
