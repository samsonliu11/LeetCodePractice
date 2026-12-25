# Time: O(n^2)
# Space: O(n)
# Topic: Dynamic Programming
class Solution:
    def minCost(self, nums: list[int], k: int) -> int:
        n = len(nums)
        # cost[i]: cheapest split of the first i numbers.
        cost = [0] + [float("inf")] * n
        for start in range(n):
            seen = [0] * n
            total = cost[start] + k
            for end in range(start, n):
                num = nums[end]
                # The second copy makes two numbers count, each further one makes one more.
                seen[num] += 1
                if seen[num] > 1:
                    total += 2 if seen[num] == 2 else 1
                if total < cost[end + 1]:
                    cost[end + 1] = total
        return cost[n]
