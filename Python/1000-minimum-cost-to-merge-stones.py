# Time: O(n^3 / k)
# Space: O(n^2)
# Topic: Dynamic Programming, Interval DP
from itertools import accumulate


class Solution:
    def mergeStones(self, stones: list[int], k: int) -> int:
        n = len(stones)
        if (n - 1) % (k - 1):
            return -1
        prefix = [0, *accumulate(stones)]
        # cost[i][j] merges stones[i..j] into as few piles as possible.
        cost = [[0] * n for _ in range(n)]
        for length in range(k, n + 1):
            for left in range(n - length + 1):
                right = left + length - 1
                # The first part always collapses to a single pile.
                cheapest = min(
                    cost[left][middle] + cost[middle + 1][right]
                    for middle in range(left, right, k - 1)
                )
                if (length - 1) % (k - 1) == 0:
                    cheapest += prefix[right + 1] - prefix[left]
                cost[left][right] = cheapest
        return cost[0][-1]
