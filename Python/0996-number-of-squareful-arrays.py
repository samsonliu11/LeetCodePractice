# Time: O(2^n * n^2)
# Space: O(2^n * n)
# Topic: Dynamic Programming, Bitmask, Graph
from collections import Counter
from math import factorial, isqrt


class Solution:
    def numSquarefulPerms(self, nums: list[int]) -> int:
        n = len(nums)
        fits = [[j for j, b in enumerate(nums) if j != i and isqrt(a + b) ** 2 == a + b]
                for i, a in enumerate(nums)]
        # ways[mask][last]: orders of the positions in mask that end with position last.
        ways = [[0] * n for _ in range(1 << n)]
        for i in range(n):
            ways[1 << i][i] = 1
        for mask, row in enumerate(ways):
            for last, count in enumerate(row):
                if count:
                    for to in fits[last]:
                        if not mask >> to & 1:
                            ways[mask | 1 << to][to] += count
        total = sum(ways[-1])
        # Equal numbers were told apart by position.
        for copies in Counter(nums).values():
            total //= factorial(copies)
        return total
