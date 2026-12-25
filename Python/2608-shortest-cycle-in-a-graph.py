# Time: O(n * (n + e))
# Space: O(n + e)
# Topic: Breadth-First Search, Graph
class Solution:
    def findShortestCycle(self, n: int, edges: list[list[int]]) -> int:
        graph = [[] for _ in range(n)]
        for u, v in edges:
            graph[u].append(v)
            graph[v].append(u)
        best = n + 1
        for source in range(n):
            distance, parent = [-1] * n, [-1] * n
            distance[source] = 0
            queue = [source]
            for u in queue:
                # Later vertices can only close cycles of at least this length.
                if 2 * distance[u] + 1 >= best:
                    break
                for v in graph[u]:
                    if distance[v] < 0:
                        distance[v] = distance[u] + 1
                        parent[v] = u
                        queue.append(v)
                    elif parent[u] != v:
                        best = min(best, distance[u] + distance[v] + 1)
        return best if best <= n else -1
