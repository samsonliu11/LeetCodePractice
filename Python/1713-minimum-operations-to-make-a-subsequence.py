# Time: O(n log n)
# Space: O(n)
# Topic: Binary Search, Longest Increasing Subsequence, Hash Table
from bisect import bisect_left


class Solution:
    def minOperations(self, target: list[int], arr: list[int]) -> int:
        position = {x: i for i, x in enumerate(target)}
        # A common subsequence visits increasing positions of target.
        tails = []
        for x in arr:
            if x in position:
                i = bisect_left(tails, position[x])
                tails[i:i + 1] = [position[x]]
        return len(target) - len(tails)
