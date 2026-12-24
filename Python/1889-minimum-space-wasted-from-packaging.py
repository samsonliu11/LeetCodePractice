# Time: O(n log n + B log B + B log n) for B boxes in total
# Space: O(n + B)
# Topic: Sorting, Binary Search
from bisect import bisect_right


class Solution:
    def minWastedSpace(self, packages: list[int], boxes: list[list[int]]) -> int:
        packages = sorted(packages)
        smallest = None
        for sizes in boxes:
            sizes = sorted(sizes)
            if sizes[-1] < packages[-1]:
                continue
            used = packed = 0
            for size in sizes:
                fitting = bisect_right(packages, size, packed)
                used += size * (fitting - packed)
                packed = fitting
            if smallest is None or used < smallest:
                smallest = used
        # Package volume is common to all suppliers; reduce only after comparing exact totals.
        return -1 if smallest is None else (smallest - sum(packages)) % (10**9 + 7)
