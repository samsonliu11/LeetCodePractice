# Time: O(n)
# Space: O(n)
# Topic: Tree, Breadth-First Search
class Solution:
    def frogPosition(self, n: int, edges: list[list[int]], t: int, target: int) -> float:
        neighbors = [[] for _ in range(n + 1)]
        for a, b in edges:
            neighbors[a].append(b)
            neighbors[b].append(a)
        # Each entry: vertex, where the frog came from, arrival time and probability.
        queue = [(1, 0, 0, 1.0)]
        for vertex, previous, time, chance in queue:
            onward = [to for to in neighbors[vertex] if to != previous]
            if vertex == target:
                # The frog is still here at time t if it has just arrived or cannot leave.
                return chance if time == t or time < t and not onward else 0.0
            queue.extend((to, vertex, time + 1, chance / len(onward)) for to in onward)
        return 0.0
