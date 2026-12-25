# Time: O(n)
# Space: O(1)
# Topic: Array, Math, Greedy
class Solution:
    def maxValueAfterReverse(self, nums: list[int]) -> int:
        total = gain = 0
        # Neighbors seen as intervals: the highest lower end and the lowest upper end.
        highest_low, lowest_high = float('-inf'), float('inf')
        for a, b in zip(nums, nums[1:]):
            size = abs(a - b)
            total += size
            # Reversing a prefix or a suffix replaces only this one difference.
            gain = max(gain, abs(nums[0] - b) - size, abs(nums[-1] - a) - size)
            highest_low = max(highest_low, min(a, b))
            lowest_high = min(lowest_high, max(a, b))
        # An inner reversal bridges the gap between two disjoint intervals twice.
        return total + max(gain, 2 * (highest_low - lowest_high))
