# Time: O((n + m) log n)
# Space: O(n + m)
# Topic: Shortest Path, Heap and Priority Queue

import heapq


class Solution:
    def reachableNodes(self, edges: list[list[int]], maxMoves: int, n: int) -> int:
        graph = [[] for _ in range(n)]
        for u, v, cnt in edges:
            graph[u].append((v, cnt + 1))
            graph[v].append((u, cnt + 1))
        dist = [maxMoves + 1] * n
        dist[0] = 0
        heap = [(0, 0)]
        while heap:
            d, u = heapq.heappop(heap)
            if d > dist[u]:
                continue
            for v, w in graph[u]:
                nd = d + w
                if nd < dist[v]:
                    dist[v] = nd
                    heapq.heappush(heap, (nd, v))
        total = sum(1 for d in dist if d <= maxMoves)
        # Leftover moves from each end walk into the edge; together they cover at most cnt nodes.
        for u, v, cnt in edges:
            from_u = max(0, maxMoves - dist[u])
            from_v = max(0, maxMoves - dist[v])
            total += min(cnt, from_u + from_v)
        return total
