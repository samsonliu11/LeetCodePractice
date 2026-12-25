# Time: O(n + e)
# Space: O(n + e)
# Topic: Graph, Breadth-First Search
class Solution:
    def secondMinimum(self, n: int, edges: list[list[int]], time: int, change: int) -> int:
        graph = [[] for _ in range(n + 1)]
        for u, v in edges:
            graph[u].append(v)
            graph[v].append(u)

        # Arrival time grows strictly with the number of edges walked, so the answer
        # belongs to the second distinct walk length; each vertex needs only its two shortest.
        first, second = [-1] * (n + 1), [-1] * (n + 1)
        first[1] = 0
        frontier, length = [1], 0
        while second[n] < 0:
            length += 1
            reached = []
            for u in frontier:
                for v in graph[u]:
                    if first[v] < 0:
                        first[v] = length
                        reached.append(v)
                    elif second[v] < 0 and first[v] < length:
                        second[v] = length
                        reached.append(v)
            frontier = reached

        now = 0
        for _ in range(second[n]):
            if now // change % 2:
                now += change - now % change
            now += time
        return now
