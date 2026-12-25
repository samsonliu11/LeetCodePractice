# Time: O(n log n)
# Space: O(n)
# Topic: Tree, Dynamic Programming, Sorting
from typing import List


class Solution:
    def placedCoins(self, edges: List[List[int]], cost: List[int]) -> List[int]:
        n = len(cost)
        neighbors = [[] for _ in range(n)]
        for a, b in edges:
            neighbors[a].append(b)
            neighbors[b].append(a)
        parent, order = [-1] * n, [0]
        for node in order:
            for child in neighbors[node]:
                if child != parent[node]:
                    parent[child] = node
                    order.append(child)

        coins = [1] * n
        kept = [[value] for value in cost]
        for node in reversed(order):
            values = sorted(kept[node])
            if len(values) >= 3:
                # The best product takes the largest value with the two next or the two lowest.
                low, high = values[0] * values[1], values[-2] * values[-3]
                coins[node] = max(0, values[-1] * low, values[-1] * high)
            if len(values) > 5:
                values = values[:2] + values[-3:]
            if node:
                kept[parent[node]] += values
            kept[node] = None
        return coins
