# Time: O(n log n)
# Space: O(n)
# Topic: Sliding Window, Sorting, Two Pointers, Counting
from collections import Counter


class Solution:
    def maxFrequency(self, nums: list[int], k: int, numOperations: int) -> int:
        nums.sort()
        n = len(nums)
        best = low = high = 0
        for value, count in sorted(Counter(nums).items()):
            # All numbers within k of an existing value can join its copies.
            while nums[low] < value - k:
                low += 1
            while high < n and nums[high] <= value + k:
                high += 1
            best = max(best, min(high - low, count + numOperations))
        start = 0
        for end, x in enumerate(nums, 1):
            # Any group of span up to 2k can meet at a new value.
            while x - nums[start] > 2 * k:
                start += 1
            best = max(best, min(end - start, numOperations))
        return best
