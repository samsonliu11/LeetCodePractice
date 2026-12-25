# Time: O(n * t) for t trips
# Space: O(n)
# Topic: Tree, Dynamic Programming, Depth-First Search
from typing import List


class Solution:
    def minimumTotalPrice(
        self, n: int, edges: List[List[int]], price: List[int], trips: List[List[int]]
    ) -> int:
        neighbors = [[] for _ in range(n)]
        for a, b in edges:
            neighbors[a].append(b)
            neighbors[b].append(a)
        parent, depth, order = [-1] * n, [0] * n, [0]
        for node in order:
            for child in neighbors[node]:
                if child != parent[node]:
                    parent[child], depth[child] = node, depth[node] + 1
                    order.append(child)

        # The shortest route of each trip is fixed, so only the visit counts matter.
        visits = [0] * n
        for a, b in trips:
            while a != b:
                if depth[a] < depth[b]:
                    a, b = b, a
                visits[a] += 1
                a = parent[a]
            visits[a] += 1

        # Cost of each subtree with its root at full price, and at half price.
        full = [price[node] * visits[node] for node in range(n)]
        half = [cost // 2 for cost in full]
        for node in reversed(order[1:]):
            full[parent[node]] += min(full[node], half[node])
            half[parent[node]] += full[node]
        return min(full[0], half[0])
