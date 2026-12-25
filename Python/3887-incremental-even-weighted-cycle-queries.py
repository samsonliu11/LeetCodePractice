# Time: O((n + e) * alpha(n))
# Space: O(n)
# Topic: Union-Find, Graph, Bit Manipulation
class Solution:
    def numberOfEdgesAdded(self, n: int, edges: list[list[int]]) -> int:
        parent = list(range(n))
        size = [1] * n
        # parity[v]: weight parity of the path from v to parent[v].
        parity = [0] * n

        def find(v):
            total = 0
            while parent[v] != v:
                total ^= parity[v]
                v = parent[v]
            return v, total

        added = 0
        for u, v, w in edges:
            (a, x), (b, y) = find(u), find(v)
            if a == b:
                added += x ^ y == w
                continue
            # Linking by size keeps the trees logarithmic without compression.
            if size[a] < size[b]:
                a, b = b, a
            parent[b] = a
            parity[b] = x ^ y ^ w
            size[a] += size[b]
            added += 1
        return added
