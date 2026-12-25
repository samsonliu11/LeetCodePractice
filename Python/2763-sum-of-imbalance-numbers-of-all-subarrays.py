# Time: O(n)
# Space: O(n)
# Topic: Counting, Hash Table, Combinatorics
class Solution:
    def sumImbalanceNumbers(self, nums: list[int]) -> int:
        n = len(nums)
        # after[i]: next position of nums[i] + 1.
        after, latest = [n] * n, {}
        for i in range(n - 1, -1, -1):
            after[i] = latest.get(nums[i] + 1, n)
            latest[nums[i]] = i
        # Every value whose successor is missing adds one, except the maximum.
        total, latest = -n * (n + 1) // 2, {}
        for i, x in enumerate(nums):
            before = max(latest.get(x, -1), latest.get(x + 1, -1))
            total += (i - before) * (after[i] - i)
            latest[x] = i
        return total
