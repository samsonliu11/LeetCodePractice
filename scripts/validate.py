#!/usr/bin/env python3
"""Compile and test solutions. Usage: validate.py [id ...]; without IDs, everything is checked."""

import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from threading import BoundedSemaphore

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"
CXX = os.environ.get("CXX", "c++")
NODE = os.environ.get("NODE", "node")
GO = os.environ.get("GO", "go")
TSC = ROOT / "node_modules" / ".bin" / "tsc"
FLAGS = ["-std=c++17", "-Wall", "-Wextra", "-Werror", "-pthread"]
SANITIZE = ["-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=undefined"]
TSAN = ["-O1", "-g", "-fsanitize=thread"]
# The pinned compiler is used as installed, offline, with bounded internal parallelism.
GO_ENV = {"GOTOOLCHAIN": "local", "GOPROXY": "off", "GOWORK": "off", "GOFLAGS": "", "GOMAXPROCS": "2"}
TESTS = {".cpp": "cpp", ".py": "python", ".ts": "typescript", ".go": "go"}
# Bounds concurrent subprocesses across all solutions and build variants.
SLOTS = BoundedSemaphore(min(8, os.cpu_count() or 1))


def run(*cmd, **env) -> str:
    with SLOTS:
        proc = subprocess.run([str(c) for c in cmd], cwd=ROOT, capture_output=True, text=True,
                              timeout=300, env={**os.environ, **env})
    if proc.returncode:
        raise RuntimeError((proc.stdout + proc.stderr).strip())
    return proc.stdout


def build_and_run(test: Path, suffix: str, flags: list) -> None:
    binary = BUILD / (test.stem + suffix)
    run(CXX, *FLAGS, *flags, test, "-o", binary)
    run(binary)


def run_typescript(solution: Path, test: Path) -> None:
    # Submissions declare global names, so each one is compiled alone with its exports appended.
    source = solution.read_text()
    if re.search(r"@ts-|[:<|&]\s*any\b|\bas any\b|^\s*(import|export)\b", source, re.M):
        raise RuntimeError("solutions must be self-contained and fully typed")
    names = re.findall(r"^(?:function\*?|class) (\w+)", source, re.M)
    work = BUILD / "typescript" / test.stem
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True)
    (work / "solution.ts").write_text(f"{source}\nexport {{ {', '.join(names)} }};\n")
    for file in (test, test.parent / "helpers.ts", test.parent / "leetcode.d.ts"):
        shutil.copy(file, work)
    (work / "tsconfig.json").write_text('{"extends": "../../../tsconfig.json", "include": ["*.ts"]}')
    run(NODE, TSC, "-p", work, "--singleThreaded")
    run(NODE, work / f"{test.stem}.js")


def run_go(solution: Path, test: Path) -> None:
    # Submissions omit the package clause and reuse names, so each one is an isolated package.
    source = solution.read_text()
    if re.search(r"^package\b|^func main\(|\"(unsafe|reflect|C)\"", source, re.M):
        raise RuntimeError("solutions must be plain submission bodies")
    work = BUILD / "go" / test.stem
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True)
    (work / "solution.go").write_text(f"package solution\n\n{source}")
    for file in (test, test.parent / "helpers_test.go", test.parent / "leetcode_test.go", test.parent / "go.mod"):
        shutil.copy(file, work)
    unformatted = run(GO + "fmt", "-l", work)
    if unformatted:
        raise RuntimeError(f"gofmt: {unformatted.strip()}")
    run(GO, "-C", work, "test", "-vet=all", "-count=1", "-p=2", "-timeout=240s", ".", **GO_ENV)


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

    marker = "#" if path.suffix == ".py" else "//"
    lines = path.read_text().splitlines()
    for line, key in zip(lines[:3] + [""] * 3, ("Time: O(", "Space: O(", "Topic: ")):
        if not line.startswith(f"{marker} {key}"):
            raise RuntimeError(f"header line must start with '{marker} {key}'")

    tests = sorted((ROOT / "tests" / TESTS[path.suffix]).glob(f"test_{numbered[1]}_*{path.suffix}"))
    if not tests:
        raise RuntimeError("no test file")
    for test in tests:
        if cpp:
            BUILD.mkdir(exist_ok=True)
            variants = [("", ["-O2"]), (".asan", SANITIZE)]
            if '#include "concurrency.h"' in test.read_text():
                variants.append((".tsan", TSAN))
            with ThreadPoolExecutor() as pool:
                list(pool.map(lambda variant: build_and_run(test, *variant), variants))
        elif path.suffix == ".ts":
            run_typescript(path, test)
        elif path.suffix == ".go":
            run_go(path, test)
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
    files += sorted((ROOT / "TypeScript").glob("*.ts")) + sorted((ROOT / "Go").glob("*.go"))
    files = [f for f in files if not ids or f.name[:4] in ids]
    if not files:
        print("no matching solutions")
        return 1
    with ThreadPoolExecutor(max_workers=len(files)) as pool:
        return 0 if all(list(pool.map(report, files))) else 1


if __name__ == "__main__":
    sys.exit(main())
