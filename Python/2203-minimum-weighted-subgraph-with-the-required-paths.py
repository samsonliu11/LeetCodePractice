# Time: O((n + m) log n)
# Space: O(n + m)
# Topic: Shortest Path

import heapq


class Solution:
    def minimumWeight(self, n: int, edges: list[list[int]], src1: int, src2: int, dest: int) -> int:
        fwd = [[] for _ in range(n)]
        rev = [[] for _ in range(n)]
        for u, v, w in edges:
            fwd[u].append((v, w))
            rev[v].append((u, w))

        def dijkstra(adj, src):
            dist = [float("inf")] * n
            dist[src] = 0
            heap = [(0, src)]
            while heap:
                d, u = heapq.heappop(heap)
                if d > dist[u]:
                    continue
                for v, w in adj[u]:
                    if d + w < dist[v]:
                        dist[v] = d + w
                        heapq.heappush(heap, (d + w, v))
            return dist

        a, b, c = dijkstra(fwd, src1), dijkstra(fwd, src2), dijkstra(rev, dest)
        # An optimal subgraph is two paths that merge at some node and share the rest to dest.
        best = min(x + y + z for x, y, z in zip(a, b, c))
        return -1 if best == float("inf") else best
