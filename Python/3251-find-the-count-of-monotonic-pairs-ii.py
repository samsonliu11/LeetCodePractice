# Time: O(n) plus one binomial coefficient
# Space: O(1)
# Topic: Combinatorics, Math
from math import comb


class Solution:
    def countOfPairs(self, nums: list[int]) -> int:
        n = len(nums)
        # Each rise of nums forces arr1 up by as much; what is left is a free non-decreasing sequence.
        room = nums[-1] - sum(max(b - a, 0) for a, b in zip(nums, nums[1:]))
        return comb(n + room, n) % 1_000_000_007 if room >= 0 else 0
