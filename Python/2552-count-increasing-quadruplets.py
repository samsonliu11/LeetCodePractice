# Time: O(n^2)
# Space: O(n)
# Topic: Dynamic Programming, Counting, Enumeration
class Solution:
    def countQuadruplets(self, nums: list[int]) -> int:
        # triples[j]: patterns i < j < k with nums[i] < nums[k] < nums[j] seen so far.
        triples = [0] * len(nums)
        total = 0
        for last, value in enumerate(nums):
            smaller = 0
            for j in range(last):
                if nums[j] < value:
                    total += triples[j]
                    smaller += 1
                else:
                    triples[j] += smaller
        return total
