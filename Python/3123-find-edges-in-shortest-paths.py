# Time: O((n + e) log n)
# Space: O(n + e)
# Topic: Dijkstra, Graph, Shortest Path
from heapq import heappop, heappush


class Solution:
    def findAnswer(self, n: int, edges: list[list[int]]) -> list[bool]:
        graph = [[] for _ in range(n)]
        for i, (a, b, w) in enumerate(edges):
            graph[a].append((b, w, i))
            graph[b].append((a, w, i))
        distance = [float("inf")] * n
        distance[0] = 0
        heap = [(0, 0)]
        while heap:
            d, u = heappop(heap)
            if u == n - 1:
                break
            if d > distance[u]:
                continue
            for v, w, _ in graph[u]:
                if d + w < distance[v]:
                    distance[v] = d + w
                    heappush(heap, (d + w, v))
        answer = [False] * len(edges)
        if distance[n - 1] == float("inf"):
            return answer
        # Walk back from the target along edges that achieve the distance exactly.
        stack, seen = [n - 1], {n - 1}
        while stack:
            v = stack.pop()
            for u, w, i in graph[v]:
                if distance[u] + w == distance[v]:
                    answer[i] = True
                    if u not in seen:
                        seen.add(u)
                        stack.append(u)
        return answer
