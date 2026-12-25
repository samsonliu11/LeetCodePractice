# Time: O(e log e)
# Space: O(n + e)
# Topic: Greedy, Union-Find, Sorting, Graph
class Solution:
    def maxStability(self, n: int, edges: list[list[int]], k: int) -> int:
        parent = list(range(n))

        def join(a, b):
            while parent[a] != a:
                parent[a] = parent[parent[a]]
                a = parent[a]
            while parent[b] != b:
                parent[b] = parent[parent[b]]
                b = parent[b]
            parent[a] = b
            return a != b

        stability, used = float("inf"), 0
        for u, v, strength, must in edges:
            if must:
                if not join(u, v):
                    return -1
                stability = min(stability, strength)
                used += 1
        # A maximum spanning tree has the fewest weak edges for every threshold simultaneously.
        chosen = []
        for u, v, strength, must in sorted(edges, key=lambda edge: -edge[2]):
            if not must and join(u, v):
                chosen.append(strength)
        if used + len(chosen) < n - 1:
            return -1
        if chosen:
            stability = min(stability, chosen[-1] * 2 if k else chosen[-1])
            # The weakest k edges are doubled, so the next one keeps its own strength.
            if k < len(chosen):
                stability = min(stability, chosen[-k - 1])
        return stability
