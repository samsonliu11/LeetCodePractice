# Time: O(n + q log n)
# Space: O(n)
# Topic: Segment Tree, Binary Search

from bisect import bisect_left, bisect_right
from collections import defaultdict


class MajorityChecker:

    def __init__(self, arr: list[int]):
        self.n = len(arr)
        self.positions = defaultdict(list)
        for i, x in enumerate(arr):
            self.positions[x].append(i)
        # Each node keeps a Boyer-Moore (candidate, surplus) pair for its range.
        self.cand = [0] * (2 * self.n)
        self.count = [0] * (2 * self.n)
        for i, x in enumerate(arr):
            self.cand[self.n + i] = x
            self.count[self.n + i] = 1
        for i in range(self.n - 1, 0, -1):
            self.cand[i], self.count[i] = self._merge(
                self.cand[2 * i], self.count[2 * i], self.cand[2 * i + 1], self.count[2 * i + 1]
            )

    @staticmethod
    def _merge(c1: int, k1: int, c2: int, k2: int) -> tuple[int, int]:
        if c1 == c2:
            return c1, k1 + k2
        if k1 >= k2:
            return c1, k1 - k2
        return c2, k2 - k1

    def query(self, left: int, right: int, threshold: int) -> int:
        # Pair cancellation is order independent, so a true majority survives any merge order.
        c, k = 0, 0
        lo, hi = left + self.n, right + self.n + 1
        cand, count, merge = self.cand, self.count, self._merge
        while lo < hi:
            if lo & 1:
                c, k = merge(c, k, cand[lo], count[lo])
                lo += 1
            if hi & 1:
                hi -= 1
                c, k = merge(c, k, cand[hi], count[hi])
            lo >>= 1
            hi >>= 1
        pos = self.positions.get(c)
        if not pos:
            return -1
        occurrences = bisect_right(pos, right) - bisect_left(pos, left)
        return c if occurrences >= threshold else -1
