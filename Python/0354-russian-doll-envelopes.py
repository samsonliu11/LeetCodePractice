# Time: O(n log n)
# Space: O(n)
# Topic: Binary Search, Sorting, Longest Increasing Subsequence
from bisect import bisect_left


class Solution:
    def maxEnvelopes(self, envelopes: list[list[int]]) -> int:
        # Descending heights keep envelopes of equal width out of one chain.
        tails = []
        for _, height in sorted(envelopes, key=lambda e: (e[0], -e[1])):
            i = bisect_left(tails, height)
            tails[i:i + 1] = [height]
        return len(tails)
