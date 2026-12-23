# Time: O(2^n * n^2)
# Space: O(2^n * n)
# Topic: Breadth-First Search, Bitmask
class Solution:
    def shortestPathLength(self, graph: list[list[int]]) -> int:
        n = len(graph)
        full = (1 << n) - 1
        level = [(1 << node, node) for node in range(n)]
        seen = set(level)
        steps = 0
        while True:
            upcoming = []
            for visited, node in level:
                if visited == full:
                    return steps
                for neighbor in graph[node]:
                    state = (visited | 1 << neighbor, neighbor)
                    if state not in seen:
                        seen.add(state)
                        upcoming.append(state)
            level = upcoming
            steps += 1
