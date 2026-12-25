# Time: O(n * t) for target t
# Space: O(t)
# Topic: Dynamic Programming, Knapsack, Prefix Sum
class Solution:
    def waysToReachTarget(self, target: int, types: list[list[int]]) -> int:
        mod = 1_000_000_007
        ways = [1] + [0] * target
        for count, marks in types:
            # sums[p]: ways[p] + ways[p - marks] + ..., so a window of count + 1 terms is a difference.
            sums = ways[:]
            for points in range(marks, target + 1):
                sums[points] += sums[points - marks]
            span = (count + 1) * marks
            ways = [(x - y) % mod for x, y in zip(sums, [0] * span + sums)]
        return ways[target]
