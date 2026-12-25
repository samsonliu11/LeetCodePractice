# Time: O(power * (n + e) * log(power * e))
# Space: O(power * e + n)
# Topic: Dijkstra, Shortest Path, Graph
from heapq import heappop, heappush


class Solution:
    def minTimeMaxPower(
        self, n: int, edges: list[list[int]], power: int, cost: list[int], source: int, target: int
    ) -> list[int]:
        graph = [[] for _ in range(n)]
        for u, v, t in edges:
            graph[u].append((v, t))
        # strongest[v]: most power among labels already settled on v.
        strongest = [-1] * n
        heap = [(0, -power, source)]
        while heap:
            time, left, u = heappop(heap)
            left = -left
            # A later arrival only matters when it brings more power than every earlier one.
            if left <= strongest[u]:
                continue
            strongest[u] = left
            if u == target:
                return [time, left]
            left -= cost[u]
            if left >= 0:
                for v, t in graph[u]:
                    if left > strongest[v]:
                        heappush(heap, (time + t, -left, v))
        return [-1, -1]
