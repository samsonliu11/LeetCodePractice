# Time: O(n)
# Space: O(1)
# Topic: Greedy, Math
class Solution:
    def minimumReplacement(self, nums: list[int]) -> int:
        total, limit = 0, nums[-1]
        for x in reversed(nums):
            # Fewest parts no larger than the limit; an even split keeps the smallest part large.
            parts = -(-x // limit)
            total += parts - 1
            limit = x // parts
        return total
