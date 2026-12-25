# Time: O(v log v + q log v) for values up to v
# Space: O(v)
# Topic: Number Theory, Counting, Binary Search, Prefix Sum
from bisect import bisect_right
from itertools import accumulate


class Solution:
    def gcdValues(self, nums: list[int], queries: list[int]) -> list[int]:
        top = max(nums)
        count = [0] * (top + 1)
        for x in nums:
            count[x] += 1
        # pairs[g]: pairs whose gcd is exactly g.
        pairs = [0] * (top + 1)
        for g in range(top, 0, -1):
            multiples = sum(count[g::g])
            pairs[g] = multiples * (multiples - 1) // 2 - sum(pairs[2 * g::g])
        ends = list(accumulate(pairs))
        return [bisect_right(ends, query) for query in queries]
