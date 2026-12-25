# Time: O(n^4 + i * n) for i order ideals of the reduced precedence graph
# Space: O(i)
# Topic: Dynamic Programming, Bitmask, Topological Sort, Graph
class Solution:
    def maxProfit(self, n: int, edges: list[list[int]], score: list[int]) -> int:
        before, after = [0] * n, [0] * n

        def link(u, v):
            # Keep both relations transitively closed.
            early, late = before[u] | 1 << u, after[v] | 1 << v
            for x in range(n):
                if early >> x & 1:
                    after[x] |= late
                if late >> x & 1:
                    before[x] |= early

        for u, v in edges:
            link(u, v)
        # If u needs no more, blocks no less and scores no more than v, u may go first.
        changed = True
        while changed:
            changed = False
            for u in range(n):
                for v in range(n):
                    if u == v or (after[u] | before[u]) >> v & 1 or score[u] > score[v]:
                        continue
                    if not before[u] & ~before[v] and not after[v] & ~after[u]:
                        link(u, v)
                        changed = True
        nodes = [(1 << v, before[v], score[v]) for v in range(n)]
        layer = {0: 0}
        for position in range(1, n + 1):
            following = {}
            for done, profit in layer.items():
                for bit, needed, value in nodes:
                    if done & bit or needed & ~done:
                        continue
                    total = profit + value * position
                    if following.get(done | bit, 0) < total:
                        following[done | bit] = total
            layer = following
        return layer[(1 << n) - 1]
