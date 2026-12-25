# Time: O(n + q log n)
# Space: O(n)
# Topic: Binary Search, Array
from bisect import bisect_right


class Solution:
    def kthRemainingInteger(self, nums: list[int], queries: list[list[int]]) -> list[int]:
        # evens[i]: even elements before index i. rank_gap[j] = half the j-th even value minus j.
        evens, rank_gap = [0], []
        for x in nums:
            if x % 2 == 0:
                rank_gap.append(x // 2 - len(rank_gap))
            evens.append(len(rank_gap))
        answer = []
        for left, right, k in queries:
            low, high = evens[left], evens[right + 1]
            # The c-th removed value is below the answer iff its gap within the slice is at most k.
            removed = bisect_right(rank_gap, k - low, low, high) - low
            answer.append(2 * (k + removed))
        return answer
