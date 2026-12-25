# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Sorting, Median, Math
class Solution:
    def minCost(self, nums: list[int], cost: list[int]) -> int:
        # The weighted median: at least half of the cost lies on either side.
        half = sum(cost) / 2
        for median, weight in sorted(zip(nums, cost)):
            half -= weight
            if half <= 0:
                break
        return sum(abs(x - median) * weight for x, weight in zip(nums, cost))
