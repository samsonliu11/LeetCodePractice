# Time: O(n)
# Space: O(1) beyond the sliced copy
# Topic: Greedy, Math, Parity
class Solution:
    def minCost(self, nums: list[int]) -> int:
        inner = nums[1:-1]
        gains = [x for x in inner if x < 0]
        total = nums[0] + nums[-1] + sum(gains)
        # Every deletion pays two elements, so an even number of inner ones is paid.
        if len(gains) % 2:
            total += min(abs(x) for x in inner)
        return total
