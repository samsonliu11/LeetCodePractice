"""Shared helpers for Python solution tests."""

from __future__ import annotations

import importlib.util
import random
import sys
import time
from pathlib import Path
from types import ModuleType

ROOT = Path(__file__).resolve().parents[2]
SEED = 20261215


class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


def load_solution(filename: str) -> ModuleType:
    """Load Python/<filename> with the names LeetCode predefines (ListNode, TreeNode)."""
    path = ROOT / "Python" / filename
    spec = importlib.util.spec_from_file_location(path.stem.replace("-", "_"), path)
    module = importlib.util.module_from_spec(spec)
    module.ListNode = ListNode
    module.TreeNode = TreeNode
    sys.dont_write_bytecode = True
    spec.loader.exec_module(module)
    return module


def rng(offset: int = 0) -> random.Random:
    return random.Random(SEED + offset)


def timed(func, *args):
    # Process CPU time, so parallel validation jobs do not inflate the measurement.
    start = time.process_time()
    value = func(*args)
    return value, time.process_time() - start
