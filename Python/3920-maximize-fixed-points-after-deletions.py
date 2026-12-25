# Time: O(n log n)
# Space: O(n)
# Topic: Longest Increasing Subsequence, Binary Search, Sorting
from bisect import bisect_left


class Solution:
    def maxFixedPoints(self, nums: list[int]) -> int:
        # Deletions needed before the element, and its value.
        points = sorted((i - x, x) for i, x in enumerate(nums) if x <= i)
        tails = []
        for _, x in points:
            i = bisect_left(tails, x)
            tails[i:i + 1] = [x]
        return len(tails)
