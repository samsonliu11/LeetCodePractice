# Time: O(n)
# Space: O(1)
# Topic: Two Pointers, Counting, Arrays
class Solution:
    def incremovableSubarrayCount(self, nums: list[int]) -> int:
        n = len(nums)
        prefix = 1
        while prefix < n and nums[prefix - 1] < nums[prefix]:
            prefix += 1
        if prefix == n:
            return n * (n + 1) // 2
        # Keep nothing on the right: any part of the increasing prefix may stay, or none.
        total = prefix + 1
        right = n - 1
        while True:
            while prefix and nums[prefix - 1] >= nums[right]:
                prefix -= 1
            total += prefix + 1
            if nums[right - 1] >= nums[right]:
                return total
            right -= 1
