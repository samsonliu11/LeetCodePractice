# Time: O(n log n + n log D) for value range D
# Space: O(n)
# Topic: Binary Search, Two Pointers
class Solution:
    def smallestDistancePair(self, nums: list[int], k: int) -> int:
        nums = sorted(nums)

        def pairs_within(distance: int) -> int:
            count = left = 0
            for right, value in enumerate(nums):
                while value - nums[left] > distance:
                    left += 1
                count += right - left
            return count

        low, high = 0, nums[-1] - nums[0]
        while low < high:
            middle = (low + high) // 2
            if pairs_within(middle) >= k:
                high = middle
            else:
                low = middle + 1
        return low
