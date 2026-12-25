# Time: O(n)
# Space: O(1)
# Topic: Number Theory, Math
class Solution:
    def maximumSum(self, nums: list[int]) -> int:
        n = len(nums)
        best = 0
        for base in range(1, n + 1):
            # Indices base * j * j multiply pairwise to perfect squares.
            total, j = 0, 1
            while base * j * j <= n:
                total += nums[base * j * j - 1]
                j += 1
            best = max(best, total)
        return best
