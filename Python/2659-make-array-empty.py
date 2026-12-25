# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Sorting
from typing import List


class Solution:
    def countOperationsToEmptyArray(self, nums: List[int]) -> int:
        n = len(nums)
        order = sorted(range(n), key=nums.__getitem__)
        # Every pass visits each remaining number once. A new pass starts whenever the
        # next smallest number lies before the previous one, with n - i numbers left.
        return n + sum(n - i for i in range(1, n) if order[i] < order[i - 1])
