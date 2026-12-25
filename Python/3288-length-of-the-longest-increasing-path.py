# Time: O(n log n)
# Space: O(n)
# Topic: Binary Search, Sorting, Longest Increasing Subsequence
from bisect import bisect_left


class Solution:
    def maxPathLength(self, coordinates: list[list[int]], k: int) -> int:
        kx, ky = coordinates[k]
        # Points comparable with point k; any longest chain of them can include it.
        near = [(x, -y) for x, y in coordinates if (x < kx and y < ky) or (x > kx and y > ky)]
        tails = []
        for _, y in sorted(near):
            i = bisect_left(tails, -y)
            tails[i:i + 1] = [-y]
        return len(tails) + 1
