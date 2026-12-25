# Time: O(e log e) for e edges
# Space: O(n + e)
# Topic: Graph, Dijkstra, Heap
from heapq import heappop, heappush
from typing import List


class Solution:
    def modifiedGraphEdges(
        self, n: int, edges: List[List[int]], source: int, destination: int, target: int
    ) -> List[List[int]]:
        weights = [weight for _, _, weight in edges]
        graph = [[] for _ in range(n)]
        for i, (a, b, _) in enumerate(edges):
            graph[a].append((b, i))
            graph[b].append((a, i))

        def dijkstra(start: int, to_goal: List[float]) -> List[float]:
            dist = [float("inf")] * n
            dist[start] = 0
            heap = [(0, start)]
            while heap:
                far, u = heappop(heap)
                if far > dist[u]:
                    continue
                for v, i in graph[u]:
                    if weights[i] < 0 and to_goal:
                        # Raise the edge just enough that no route through it beats the target.
                        weights[i] = max(1, target - far - to_goal[v])
                    # abs() reads a still unknown weight as the minimum, 1.
                    if far + abs(weights[i]) < dist[v]:
                        dist[v] = far + abs(weights[i])
                        heappush(heap, (dist[v], v))
            return dist

        to_goal = dijkstra(destination, [])
        if to_goal[source] > target or dijkstra(source, to_goal)[destination] != target:
            return []
        return [[a, b, weight] for (a, b, _), weight in zip(edges, weights)]
