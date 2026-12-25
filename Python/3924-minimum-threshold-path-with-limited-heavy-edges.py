# Time: O((n + e) log e)
# Space: O(n + e)
# Topic: Binary Search, Breadth-First Search, Graph
from collections import deque


class Solution:
    def minimumThreshold(
        self, n: int, edges: list[list[int]], source: int, target: int, k: int
    ) -> int:
        graph = [[] for _ in range(n)]
        for u, v, w in edges:
            graph[u].append((v, w))
            graph[v].append((u, w))

        def feasible(threshold):
            heavy = [k + 1] * n
            heavy[source] = 0
            queue = deque([source])
            while queue:
                u = queue.popleft()
                if u == target:
                    return True
                for v, w in graph[u]:
                    # Light edges are free, so 0-1 BFS yields the fewest heavy ones.
                    if w <= threshold:
                        if heavy[u] < heavy[v]:
                            heavy[v] = heavy[u]
                            queue.appendleft(v)
                    elif heavy[u] + 1 < heavy[v]:
                        heavy[v] = heavy[u] + 1
                        queue.append(v)
            return False

        candidates = sorted({0, *(w for _, _, w in edges)})
        low, high = 0, len(candidates)
        while low < high:
            middle = (low + high) // 2
            if feasible(candidates[middle]):
                high = middle
            else:
                low = middle + 1
        return candidates[low] if low < len(candidates) else -1
