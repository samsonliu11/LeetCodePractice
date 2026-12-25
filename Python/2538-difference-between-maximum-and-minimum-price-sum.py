# Time: O(n)
# Space: O(n)
# Topic: Tree, Dynamic Programming
class Solution:
    def maxOutput(self, n: int, edges: list[list[int]], price: list[int]) -> int:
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

        # Prices are positive, so the cost is the best path sum without one of its two ends.
        full = price[:]  # Best sum of a path going down from the node.
        cut = [0] * n  # The same without the price of the lowest node.
        best = 0
        for node in reversed(order[1:]):
            up = parent[node]
            best = max(best, full[up] + cut[node], cut[up] + full[node])
            full[up] = max(full[up], full[node] + price[up])
            cut[up] = max(cut[up], cut[node] + price[up])
        return best
