# Time: O(n * c) for the largest count c
# Space: O(c)
# Topic: Dynamic Programming, Prefix Sum, Counting
from itertools import accumulate


class Solution:
    def numberOfPermutations(self, n: int, requirements: list[list[int]]) -> int:
        mod = 1_000_000_007
        wanted = dict(requirements)
        top = max(wanted.values())
        # ways[c]: orders of the prefix with c inversions.
        ways = [1] + [0] * top
        for end in range(n):
            # The new last element adds between 0 and end inversions.
            sums = list(accumulate(ways))
            ways = [(a - b) % mod for a, b in zip(sums, [0] * (end + 1) + sums)]
            if end in wanted:
                kept = ways[wanted[end]]
                ways = [0] * (top + 1)
                ways[wanted[end]] = kept
        return ways[wanted[n - 1]]
