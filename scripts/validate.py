#!/usr/bin/env python3
"""Compile and test solutions. Usage: validate.py [id ...]; without IDs, everything is checked."""

import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"
CXX = os.environ.get("CXX", "c++")
FLAGS = ["-std=c++17", "-Wall", "-Wextra", "-Werror"]
SANITIZE = ["-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=undefined"]


def run(*cmd, **env) -> None:
    proc = subprocess.run([str(c) for c in cmd], cwd=ROOT, capture_output=True, text=True,
                          timeout=300, env={**os.environ, **env})
    if proc.returncode:
        raise RuntimeError((proc.stdout + proc.stderr).strip())


def check(path: Path) -> str:
    cpp = path.suffix == ".cpp"
    numbered = re.match(r"(\d{4})-[a-z0-9-]+\.", path.name)
    if not numbered:
        # Exercises without a LeetCode number are standalone files that only have to build.
        if cpp:
            run(CXX, *FLAGS, "-fsyntax-only", path)
        else:
            compile(path.read_text(), str(path), "exec")
        return "compiled"

    marker = "//" if cpp else "#"
    lines = path.read_text().splitlines()
    for line, key in zip(lines[:2] + [""] * 2, ("Time", "Space")):
        if not line.startswith(f"{marker} {key}: O("):
            raise RuntimeError(f"header must start with '{marker} Time: O(...)' and '{marker} Space: O(...)'")

    tests = sorted((ROOT / "tests" / ("cpp" if cpp else "python")).glob(f"test_{numbered[1]}_*{path.suffix}"))
    if not tests:
        raise RuntimeError("no test file")
    for test in tests:
        if cpp:
            BUILD.mkdir(exist_ok=True)
            for name, flags in ((test.stem, ["-O2"]), (test.stem + ".asan", SANITIZE)):
                run(CXX, *FLAGS, *flags, test, "-o", BUILD / name)
                run(BUILD / name)
        else:
            run(sys.executable, "-m", "unittest", test.stem, PYTHONPATH=str(test.parent))
    return "tested"


def report(path: Path) -> bool:
    name = path.relative_to(ROOT)
    try:
        print(f"PASS  {name} ({check(path)})")
        return True
    except (RuntimeError, SyntaxError, subprocess.TimeoutExpired) as error:
        print(f"FAIL  {name}\n{error}")
        return False


def main() -> int:
    ids = {f"{int(arg):04d}" for arg in sys.argv[1:]}
    files = sorted((ROOT / "C++").glob("*.cpp")) + sorted((ROOT / "Python").glob("*.py"))
    files = [f for f in files if not ids or f.name[:4] in ids]
    if not files:
        print("no matching solutions")
        return 1
    with ThreadPoolExecutor(max_workers=4) as pool:
        return 0 if all(list(pool.map(report, files))) else 1


if __name__ == "__main__":
    sys.exit(main())
