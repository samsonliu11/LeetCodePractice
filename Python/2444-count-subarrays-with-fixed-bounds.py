# Time: O(n)
# Space: O(1)
# Topic: Sliding Window, Counting
class Solution:
    def countSubarrays(self, nums: list[int], minK: int, maxK: int) -> int:
        # Latest positions of an out-of-range value, of minK and of maxK.
        invalid = low = high = -1
        total = 0
        for i, num in enumerate(nums):
            if not minK <= num <= maxK:
                invalid = i
            if num == minK:
                low = i
            if num == maxK:
                high = i
            # Valid starts lie after the last invalid value and reach back over both bounds.
            total += max(0, min(low, high) - invalid)
        return total
