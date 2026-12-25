# Time: O(n log n)
# Space: O(n)
# Topic: Binary Search, Sliding Window, Counting
class Solution:
    def medianOfUniquenessArray(self, nums: list[int]) -> int:
        n = len(nums)
        half = (n * (n + 1) // 2 + 1) // 2

        def at_most(limit):
            # Subarrays with no more than limit distinct values.
            count = [0] * (max(nums) + 1)
            start = distinct = total = 0
            for end, x in enumerate(nums, 1):
                if not count[x]:
                    distinct += 1
                count[x] += 1
                while distinct > limit:
                    y = nums[start]
                    start += 1
                    count[y] -= 1
                    if not count[y]:
                        distinct -= 1
                total += end - start
            return total

        low, high = 1, len(set(nums))
        while low < high:
            middle = (low + high) // 2
            if at_most(middle) >= half:
                high = middle
            else:
                low = middle + 1
        return low
