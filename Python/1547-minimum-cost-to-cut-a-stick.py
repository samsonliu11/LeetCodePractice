# Time: O(c^3) for c cuts
# Space: O(c^2)
# Topic: Dynamic Programming, Interval DP
class Solution:
    def minCost(self, n: int, cuts: list[int]) -> int:
        points = [0, *sorted(cuts), n]
        size = len(points)
        # cost[i][j] is the cheapest way to finish all cuts strictly between points i and j.
        cost = [[0] * size for _ in range(size)]
        for left in range(size - 3, -1, -1):
            for right in range(left + 2, size):
                cheapest = min(cost[left][cut] + cost[cut][right] for cut in range(left + 1, right))
                cost[left][right] = cheapest + points[right] - points[left]
        return cost[0][-1]
