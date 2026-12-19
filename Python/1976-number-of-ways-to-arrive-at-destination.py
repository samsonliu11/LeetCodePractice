# Time: O(m log n)
# Space: O(n + m)
# Topic: Shortest Path, Dynamic Programming

import heapq


class Solution:
    def countPaths(self, n: int, roads: list[list[int]]) -> int:
        mod = 10**9 + 7
        graph = [[] for _ in range(n)]
        for u, v, t in roads:
            graph[u].append((v, t))
            graph[v].append((u, t))
        dist = [float("inf")] * n
        ways = [0] * n
        dist[0], ways[0] = 0, 1
        heap = [(0, 0)]
        while heap:
            d, u = heapq.heappop(heap)
            if d > dist[u]:
                continue
            # u is settled, so ways[u] already sums every shortest predecessor.
            for v, t in graph[u]:
                nd = d + t
                if nd < dist[v]:
                    dist[v] = nd
                    ways[v] = ways[u]
                    heapq.heappush(heap, (nd, v))
                elif nd == dist[v]:
                    ways[v] = (ways[v] + ways[u]) % mod
        return ways[n - 1] % mod
