# Time: O(2^(n/2))
# Space: O(2^(n/2))
# Topic: Meet in the Middle, Two Pointers
class Solution:
    def minAbsDifference(self, nums: list[int], goal: int) -> int:
        middle = len(nums) // 2
        left = self._subset_sums(nums[:middle])
        right = self._subset_sums(nums[middle:])
        best = abs(goal)
        i = 0
        j = len(right) - 1
        while i < len(left) and j >= 0:
            difference = left[i] + right[j] - goal
            if difference == 0:
                return 0
            if difference > 0:
                j -= 1
            else:
                i += 1
                difference = -difference
            if difference < best:
                best = difference
        return best

    @staticmethod
    def _subset_sums(nums: list[int]) -> list[int]:
        sums = [0]
        for num in nums:
            # Both halves are sorted runs, which Timsort merges in linear time.
            sums = sorted(sums + [total + num for total in sums])
        return sums
