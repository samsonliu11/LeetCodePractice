# Time: O(n)
# Space: O(1)
# Topic: Greedy, Math
class Solution:
    def minCostToEqualizeArray(self, nums: list[int], cost1: int, cost2: int) -> int:
        n, total, least, most = len(nums), sum(nums), min(nums), max(nums)
        if n <= 2 or cost2 >= 2 * cost1:
            return (n * most - total) * cost1 % 1_000_000_007

        def cost(target):
            missing = n * target - total
            # Pairs need different indices, so the largest deficit can exceed all others.
            pairs = min(missing // 2, missing - (target - least))
            return pairs * cost2 + (missing - 2 * pairs) * cost1

        # Beyond this target the largest deficit no longer dominates.
        balanced = (total - 2 * least) // (n - 2)
        targets = [most, most + 1] + [balanced + i for i in range(-1, 4)]
        return min(cost(target) for target in targets if target >= most) % 1_000_000_007
