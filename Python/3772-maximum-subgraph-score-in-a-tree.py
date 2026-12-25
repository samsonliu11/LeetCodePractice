# Time: O(n)
# Space: O(n)
# Topic: Tree, Dynamic Programming, Depth-First Search
class Solution:
    def maxSubgraphScore(self, n: int, edges: list[list[int]], good: list[int]) -> list[int]:
        graph = [[] for _ in range(n)]
        for a, b in edges:
            graph[a].append(b)
            graph[b].append(a)
        parent, order = [-1] * n, [0]
        for u in order:
            for v in graph[u]:
                if v != parent[u]:
                    parent[v] = u
                    order.append(v)
        # best[v] first covers the subtree of v only.
        best = [2 * value - 1 for value in good]
        for v in reversed(order[1:]):
            if best[v] > 0:
                best[parent[v]] += best[v]
        for v in order[1:]:
            # Then add what the parent offers without the contribution of v itself.
            outside = best[parent[v]] - max(best[v], 0)
            if outside > 0:
                best[v] += outside
        return best
