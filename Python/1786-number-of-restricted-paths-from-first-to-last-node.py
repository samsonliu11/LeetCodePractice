# Time: O(m log n)
# Space: O(n + m)
# Topic: Shortest Path

import heapq


class Solution:
    def countRestrictedPaths(self, n: int, edges: list[list[int]]) -> int:
        mod = 10 ** 9 + 7
        adj = [[] for _ in range(n + 1)]
        for u, v, w in edges:
            adj[u].append((v, w))
            adj[v].append((u, w))
        dist = [float("inf")] * (n + 1)
        dist[n] = 0
        heap = [(0, n)]
        order = []
        while heap:
            d, u = heapq.heappop(heap)
            if d > dist[u]:
                continue
            order.append(u)
            for v, w in adj[u]:
                if d + w < dist[v]:
                    dist[v] = d + w
                    heapq.heappush(heap, (d + w, v))
        # Restricted edges point to strictly closer nodes, so Dijkstra order is a topological order.
        ways = [0] * (n + 1)
        ways[n] = 1
        for u in order:
            if u == n:
                continue
            ways[u] = sum(ways[v] for v, _ in adj[u] if dist[v] < dist[u]) % mod
            if u == 1:
                break
        return ways[1]
