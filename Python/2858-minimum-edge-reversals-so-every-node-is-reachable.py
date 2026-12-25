# Time: O(n)
# Space: O(n)
# Topic: Tree, Dynamic Programming, Breadth-First Search
class Solution:
    def minEdgeReversals(self, n: int, edges: list[list[int]]) -> list[int]:
        graph = [[] for _ in range(n)]
        for u, v in edges:
            graph[u].append((v, 1))
            graph[v].append((u, -1))
        # shift[v]: change in reversals when the root moves from node 0 to v.
        shift, order = [None] * n, [0]
        shift[0] = total = 0
        for u in order:
            for v, step in graph[u]:
                if shift[v] is None:
                    # An edge v -> u must be flipped for root 0 but not for root v.
                    shift[v] = shift[u] + step
                    total += step < 0
                    order.append(v)
        return [total + change for change in shift]
