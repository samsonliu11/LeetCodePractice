#!/usr/bin/env python3
"""Validate solutions: naming, headers, metadata, compilation, tests, sanitizers."""

from __future__ import annotations

import argparse
import ast
import io
import json
import os
import re
import shutil
import subprocess
import sys
import time
import tokenize
from concurrent.futures import ThreadPoolExecutor
from dataclasses import asdict, dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CPP_DIR = ROOT / "C++"
PY_DIR = ROOT / "Python"
CPP_TESTS = ROOT / "tests" / "cpp"
PY_TESTS = ROOT / "tests" / "python"
BUILD = ROOT / "build"
PROBLEMS = ROOT / "metadata" / "problems.json"

CXX = os.environ.get("CXX", "c++")
CXX_FLAGS = ["-std=c++17", "-O2", "-Wall", "-Wextra"]
SANITIZE_FLAGS = [
    "-std=c++17", "-O1", "-g", "-Wall", "-Wextra",
    "-fsanitize=address,undefined", "-fno-omit-frame-pointer", "-fno-sanitize-recover=undefined",
]
TEST_TIMEOUT = 300

CATEGORIES = [
    "Dynamic Programming", "Bitmask DP", "Graph Algorithms", "Shortest Path", "Network Flow",
    "Minimum Spanning Tree", "Union Find", "Topological Sort", "Segment Tree", "Fenwick Tree",
    "Advanced String Algorithms", "Computational Geometry", "Line Sweep", "Greedy",
    "Mathematical Algorithms", "Number Theory", "Combinatorics", "Game Theory",
    "Advanced Data Structures", "Ordered Set", "Trie", "Heap and Priority Queue", "Monotonic Stack",
    "Trees and Binary Search Trees", "Backtracking", "Binary Search", "Bit Manipulation",
    "Array", "Hash Table", "Two Pointers", "Sliding Window", "Linked List", "Stack", "Queue",
    "Math", "Sorting", "Divide and Conquer", "Design", "Prefix Sum", "Matrix", "Simulation",
    "Geometry", "Topological Sort", "Breadth-First Search", "Depth-First Search",
]

NAME_RE = re.compile(r"^(\d{4})-([a-z0-9]+(?:-[a-z0-9]+)*)\.(cpp|py)$")
HEADER_KEYS = ("Time", "Space", "Topic")
MAX_COMMENT_LINE = 100
MAX_COMMENT_RUN = 2
SEPARATOR_RE = re.compile(r"([-=*#/_~+])\1{3,}")
CPP_LITERAL_RE = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'')


@dataclass
class Result:
    lang: str
    problem_id: int | None
    path: str
    ok: bool = True
    errors: list[str] = field(default_factory=list)
    summary: str = ""
    seconds: float = 0.0

    def fail(self, message: str) -> None:
        self.ok = False
        self.errors.append(message)


def rel(path: Path) -> str:
    return path.relative_to(ROOT).as_posix()


def run(cmd: list[str], timeout: int = TEST_TIMEOUT, env: dict | None = None) -> tuple[int, str]:
    try:
        proc = subprocess.run(
            cmd, cwd=ROOT, capture_output=True, text=True, timeout=timeout,
            env={**os.environ, **(env or {})},
        )
    except subprocess.TimeoutExpired:
        return 124, f"timed out after {timeout}s: {' '.join(cmd)}"
    return proc.returncode, (proc.stdout + proc.stderr).strip()


def check_header(path: Path, marker: str, result: Result) -> dict[str, str]:
    """Lines 1-3 must be exactly '<marker> Time: O(...)', '<marker> Space: O(...)', '<marker> Topic: ...'."""
    lines = path.read_text().splitlines()
    header = {}
    for index, key in enumerate(HEADER_KEYS):
        line = lines[index] if index < len(lines) else ""
        value = r"O\(.+?\).*" if key != "Topic" else r"\S.*"
        match = re.fullmatch(rf"{re.escape(marker)} {key}: ({value})", line)
        if match is None or match.group(1) != match.group(1).strip():
            result.fail(f"line {index + 1} must be '{marker} {key}: ...' (single spaces): {line!r}")
        else:
            header[key] = match.group(1)
    if len(lines) > 3 and lines[3].strip():
        result.fail("line 4 must be blank after the complexity header")
    return header


def comment_lines(path: Path) -> list[tuple[int, str, bool]]:
    """(line number, comment text, whether the line holds only the comment), header excluded."""
    source = path.read_text()
    found = []
    if path.suffix == ".py":
        for token in tokenize.generate_tokens(io.StringIO(source).readline):
            if token.type == tokenize.COMMENT:
                line = token.line.rstrip("\n")
                found.append((token.start[0], token.string[1:].strip(), line.strip().startswith("#")))
    else:
        for number, line in enumerate(source.splitlines(), 1):
            code = CPP_LITERAL_RE.sub('""', line)
            if "//" in code:
                found.append((number, code.split("//", 1)[1].strip(), code.strip().startswith("//")))
    return [entry for entry in found if entry[0] > 3]


def lint_comments(path: Path, result: Result) -> None:
    source = path.read_text()
    lines = source.splitlines()
    if path.suffix == ".py":
        tree = ast.parse(source)
        for node in [tree, *ast.walk(tree)]:
            if isinstance(node, (ast.Module, ast.ClassDef, ast.FunctionDef, ast.AsyncFunctionDef)):
                if ast.get_docstring(node, clean=False) is not None:
                    result.fail(f"docstring at line {node.body[0].lineno}; use a short '#' comment if needed")
    elif "/*" in CPP_LITERAL_RE.sub('""', source):
        result.fail("block comment found; use short '//' comments")

    run_length, previous = 0, -1
    for number, text, whole_line in comment_lines(path):
        if len(lines[number - 1]) > MAX_COMMENT_LINE:
            result.fail(f"line {number}: comment line longer than {MAX_COMMENT_LINE} characters")
        if SEPARATOR_RE.search(text):
            result.fail(f"line {number}: decorative separator in comment")
        if not text:
            result.fail(f"line {number}: empty comment")
        run_length = run_length + 1 if whole_line and number == previous + 1 else int(whole_line)
        previous = number if whole_line else -1
        if run_length == MAX_COMMENT_RUN + 1:
            result.fail(f"line {number}: more than {MAX_COMMENT_RUN} consecutive comment lines")


def check_static(path: Path, lang: str, marker: str, problems: dict, result: Result) -> str | None:
    match = NAME_RE.match(path.name)
    if not match:
        result.fail(f"filename does not match XXXX-problem-slug.{path.suffix[1:]}")
        return None
    problem_id, slug = int(match.group(1)), match.group(2)
    result.problem_id = problem_id
    meta = problems.get(str(problem_id))
    if meta is None:
        result.fail("missing entry in metadata/problems.json")
    else:
        if meta["slug"] != slug:
            result.fail(f"slug mismatch: file '{slug}', official '{meta['slug']}'")
        if meta["difficulty"] not in ("Medium", "Hard"):
            result.fail(f"difficulty is {meta['difficulty']}; only Medium and Hard are allowed")
        if meta.get("paid_only"):
            result.fail("premium problem")

    header = check_header(path, marker, result)
    lint_comments(path, result)
    if "Topic" in header:
        unknown = [t for t in (s.strip() for s in header["Topic"].split(",")) if t not in CATEGORIES]
        if unknown:
            result.fail(f"unknown topic(s): {', '.join(unknown)}")

    tests_dir, suffix = (CPP_TESTS, "cpp") if lang == "cpp" else (PY_TESTS, "py")
    tests = sorted(tests_dir.glob(f"test_{problem_id:04d}_*.{suffix}"))
    if not tests:
        result.fail(f"no test file tests/{lang}/test_{problem_id:04d}_*.{suffix}")
        return None
    return tests[0].as_posix()


def validate_cpp(path: Path, problems: dict, sanitize: bool) -> Result:
    result = Result("cpp", None, rel(path))
    start = time.perf_counter()
    test = check_static(path, "cpp", "//", problems, result)

    code, out = run([CXX, *CXX_FLAGS, "-include", str(CPP_TESTS / "leetcode.h"),
                     "-c", str(path), "-o", os.devnull])
    if code != 0:
        result.fail(f"compilation failed:\n{out}")
    elif out:
        result.fail(f"compiler warnings:\n{out}")

    if test and result.ok:
        run_cpp_test(Path(test), result, sanitize)
    result.seconds = time.perf_counter() - start
    return result


def run_cpp_test(test: Path, result: Result, sanitize: bool) -> None:
    BUILD.mkdir(exist_ok=True)
    binary = BUILD / test.stem
    code, out = run([CXX, *CXX_FLAGS, str(test), "-o", str(binary)])
    if code != 0 or out:
        result.fail(f"test build failed or warned ({rel(test)}):\n{out}")
        return
    code, out = run([str(binary)])
    result.summary = out.splitlines()[-1] if out else ""
    if code != 0:
        result.fail(f"test failed ({rel(test)}):\n{out}")
        return
    if sanitize:
        binary = BUILD / f"{test.stem}.asan"
        code, out = run([CXX, *SANITIZE_FLAGS, str(test), "-o", str(binary)])
        if code != 0:
            result.fail(f"sanitizer build failed ({rel(test)}):\n{out}")
            return
        code, out = run([str(binary)], env={"ASAN_OPTIONS": "detect_leaks=0"
                                            if sys.platform == "darwin" else "detect_leaks=1"})
        if code != 0:
            result.fail(f"sanitizer run failed ({rel(test)}):\n{out}")


def validate_python(path: Path, problems: dict) -> Result:
    result = Result("python", None, rel(path))
    start = time.perf_counter()
    test = check_static(path, "python", "#", problems, result)
    try:
        compile(path.read_text(), str(path), "exec", dont_inherit=True)
    except SyntaxError as error:
        result.fail(f"syntax error: {error}")
    if test and result.ok:
        code, out = run([sys.executable, "-m", "unittest", "-v", Path(test).stem],
                        env={"PYTHONPATH": str(PY_TESTS), "PYTHONDONTWRITEBYTECODE": "1"})
        lines = [line for line in out.splitlines() if line.startswith("Ran ") or line in ("OK", "FAILED")]
        result.summary = " ".join(lines)
        if code != 0:
            result.fail(f"test failed ({rel(Path(test))}):\n{out}")
    result.seconds = time.perf_counter() - start
    return result


def validate_practice(sanitize: bool) -> list[Result]:
    results = []
    for source in sorted(ROOT.glob("practice/**/*")):
        if source.suffix in (".cpp", ".py"):
            result = Result("practice", None, rel(source))
            check_header(source, "//" if source.suffix == ".cpp" else "#", result)
            lint_comments(source, result)
            results.append(result)
    for test in sorted(CPP_TESTS.glob("test_practice_*.cpp")):
        result = Result("practice", None, rel(test))
        start = time.perf_counter()
        run_cpp_test(test, result, sanitize)
        result.seconds = time.perf_counter() - start
        results.append(result)
    return results


def validate_scripts() -> list[Result]:
    result = Result("scripts", None, "tests/scripts")
    start = time.perf_counter()
    code, out = run([sys.executable, "-m", "unittest", "discover", "-s", "tests/scripts", "-t", "tests/scripts"],
                    env={"PYTHONDONTWRITEBYTECODE": "1"})
    result.summary = " ".join(line for line in out.splitlines() if line.startswith("Ran ") or line in ("OK", "FAILED"))
    if code != 0:
        result.fail(f"script tests failed:\n{out}")
    result.seconds = time.perf_counter() - start
    return [result]


MIN_PYTHON = (3, 10)


def ensure_modern_python() -> None:
    """Solutions use 3.10+ syntax such as `X | None`; re-run under a newer interpreter when PATH finds an older one."""
    if sys.version_info >= MIN_PYTHON:
        return
    for name in ("python3.14", "python3.13", "python3.12", "python3.11", "python3.10", "/usr/local/bin/python3"):
        path = shutil.which(name)
        probe = f"import sys; sys.exit(sys.version_info < {MIN_PYTHON})"
        if path and subprocess.run([path, "-c", probe]).returncode == 0:
            os.execv(path, [path, *sys.argv])
    sys.exit(f"validate.py needs Python {'.'.join(map(str, MIN_PYTHON))}+, found {sys.version.split()[0]}")


def main() -> int:
    ensure_modern_python()
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--lang", choices=["cpp", "python", "all"], default="all")
    parser.add_argument("--ids", help="comma-separated problem IDs to validate")
    parser.add_argument("--no-sanitize", action="store_true", help="skip ASan/UBSan runs")
    parser.add_argument("--json", type=Path, help="write machine-readable results here")
    parser.add_argument("--jobs", type=int, default=os.cpu_count() or 2)
    parser.add_argument("--quiet", action="store_true", help="print only failures and the summary")
    args = parser.parse_args()

    problems = json.loads(PROBLEMS.read_text())["problems"] if PROBLEMS.exists() else {}
    wanted = {int(x) for x in args.ids.split(",")} if args.ids else None

    def selected(path: Path) -> bool:
        match = NAME_RE.match(path.name)
        return wanted is None or (match is not None and int(match.group(1)) in wanted)

    jobs = []
    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        if args.lang in ("cpp", "all"):
            jobs += [pool.submit(validate_cpp, p, problems, not args.no_sanitize)
                     for p in sorted(CPP_DIR.glob("*.cpp")) if selected(p)]
        if args.lang in ("python", "all"):
            jobs += [pool.submit(validate_python, p, problems)
                     for p in sorted(PY_DIR.glob("*.py")) if selected(p)]
        if wanted is None and args.lang == "all":
            jobs.append(pool.submit(validate_practice, not args.no_sanitize))
            jobs.append(pool.submit(validate_scripts))
        results: list[Result] = []
        for job in jobs:
            value = job.result()
            results.extend(value if isinstance(value, list) else [value])

    orphans = sorted(PY_TESTS.glob("test_*.py")) + sorted(CPP_TESTS.glob("test_[0-9]*.cpp"))
    for path in orphans if wanted is None else []:
        match = re.match(r"test_(\d{4})_", path.name)
        source_dir, suffix = (PY_DIR, "py") if path.suffix == ".py" else (CPP_DIR, "cpp")
        if match and not list(source_dir.glob(f"{match.group(1)}-*.{suffix}")):
            orphan = Result("test", int(match.group(1)), rel(path))
            orphan.fail("test file has no matching solution")
            results.append(orphan)

    failed = [r for r in results if not r.ok]
    for r in failed if args.quiet else results:
        status = "PASS" if r.ok else "FAIL"
        print(f"{status}  {r.path:<60} {r.seconds:6.2f}s  {r.summary}")
        for error in r.errors:
            print("      " + error.replace("\n", "\n      "))
    print(f"\n{len(results) - len(failed)}/{len(results)} passed")

    if args.json:
        args.json.write_text(json.dumps([asdict(r) for r in results], indent=2) + "\n")
    return 1 if failed or not results else 0


if __name__ == "__main__":
    sys.exit(main())
