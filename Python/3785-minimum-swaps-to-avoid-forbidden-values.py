# Time: O(n)
# Space: O(n)
# Topic: Greedy, Hash Table, Counting
from collections import Counter


class Solution:
    def minSwaps(self, nums: list[int], forbidden: list[int]) -> int:
        # Every copy of a value needs its own index that allows it.
        if max((Counter(nums) + Counter(forbidden)).values()) > len(nums):
            return -1
        clashes = Counter(x for x, y in zip(nums, forbidden) if x == y)
        if not clashes:
            return 0
        # One swap solves two clashes of different values, but only one of a majority value.
        return max((sum(clashes.values()) + 1) // 2, max(clashes.values()))
