# Time: O(n log n)
# Space: O(n)
# Topic: Math, Sorting, Combinatorics
class Solution:
    def sumSubseqWidths(self, nums: list[int]) -> int:
        mod = 10**9 + 7
        ordered = sorted(nums)
        total, power = 0, 1
        # Rank i is the maximum of 2^i subsequences and, mirrored, the minimum of as many.
        for high, low in zip(ordered, reversed(ordered)):
            total = (total + (high - low) * power) % mod
            power = power * 2 % mod
        return total
