# Time: O(n log n)
# Space: O(n)
# Topic: Merge Sort, Two Pointers
class Solution:
    def reversePairs(self, nums: list[int]) -> int:
        return self._count_and_sort(nums)[0]

    def _count_and_sort(self, nums: list[int]) -> tuple[int, list[int]]:
        if len(nums) < 2:
            return 0, nums
        middle = len(nums) // 2
        left_count, left = self._count_and_sort(nums[:middle])
        right_count, right = self._count_and_sort(nums[middle:])
        count = left_count + right_count
        matched = 0
        for value in left:
            while matched < len(right) and value > 2 * right[matched]:
                matched += 1
            count += matched
        # Timsort merges two sorted runs in linear time.
        return count, sorted(left + right)
