# Time: O(n log n)
# Space: O(n)
# Topic: Binary Search, Longest Increasing Subsequence, Greedy
from bisect import bisect_right


class Solution:
    def kIncreasing(self, arr: list[int], k: int) -> int:
        changes = len(arr)
        for start in range(k):
            # Whatever is outside a longest non-decreasing subsequence can copy a neighbor.
            tails = []
            for x in arr[start::k]:
                i = bisect_right(tails, x)
                tails[i:i + 1] = [x]
            changes -= len(tails)
        return changes
