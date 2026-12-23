# Time: O((V + E) log E)
# Space: O(V + E)
# Topic: Graph, Dijkstra
from heapq import heappop, heappush


class Solution:
    def maxProbability(self, n: int, edges: list[list[int]], succProb: list[float], start_node: int, end_node: int) -> float:
        graph = [[] for _ in range(n)]
        for (a, b), probability in zip(edges, succProb):
            graph[a].append((b, probability))
            graph[b].append((a, probability))
        best = [0.0] * n
        best[start_node] = 1.0
        frontier = [(-1.0, start_node)]
        while frontier:
            negated, node = heappop(frontier)
            if node == end_node:
                return -negated
            if -negated < best[node]:
                continue
            for neighbor, probability in graph[node]:
                candidate = -negated * probability
                if candidate > best[neighbor]:
                    best[neighbor] = candidate
                    heappush(frontier, (-candidate, neighbor))
        return 0.0
