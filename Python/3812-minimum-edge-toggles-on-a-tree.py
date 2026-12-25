# Time: O(n)
# Space: O(n)
# Topic: Tree, Greedy, Topological Sort
class Solution:
    def minimumFlips(self, n: int, edges: list[list[int]], start: str, target: str) -> list[int]:
        graph = [[] for _ in range(n)]
        for i, (a, b) in enumerate(edges):
            graph[a].append((b, i))
            graph[b].append((a, i))
        above, order = [(-1, -1)] * n, [0]
        for u in order:
            for v, i in graph[u]:
                if v != above[u][0]:
                    above[v] = (u, i)
                    order.append(v)
        wrong = [a != b for a, b in zip(start, target)]
        chosen = []
        # Only the edge above a finished subtree can still repair its root.
        for v in reversed(order[1:]):
            if wrong[v]:
                parent, i = above[v]
                wrong[parent] = not wrong[parent]
                chosen.append(i)
        return [-1] if wrong[0] else sorted(chosen)
