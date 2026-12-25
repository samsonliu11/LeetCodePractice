# Time: O(n * k)
# Space: O(k)
# Topic: Dynamic Programming, Knapsack, Counting
class Solution:
    def sumOfPower(self, nums: list[int], k: int) -> int:
        mod = 1_000_000_007
        # A number is left out, only in the outer subsequence, or also in the one with sum k.
        ways = [1] + [0] * k
        for x in nums:
            shifted = [0] * min(x, k + 1) + ways
            ways = [(2 * a + b) % mod for a, b in zip(ways, shifted)]
        return ways[k]
