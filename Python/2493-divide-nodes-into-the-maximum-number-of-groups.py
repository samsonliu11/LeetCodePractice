# Time: O(n * (n + E))
# Space: O(n + E)
# Topic: Graph, Breadth-First Search, Bitmask
class Solution:
    def magnificentSets(self, n: int, edges: list[list[int]]) -> int:
        # Adjacency rows are integer bitsets, so a layer expands with a few word operations.
        adjacent = [0] * n
        for a, b in edges:
            adjacent[a - 1] |= 1 << b - 1
            adjacent[b - 1] |= 1 << a - 1
        deepest = {}
        for start in range(n):
            layer = seen = 1 << start
            groups = 0
            while layer:
                groups += 1
                reached = 0
                rest = layer
                while rest:
                    lowest = rest & -rest
                    reached |= adjacent[lowest.bit_length() - 1]
                    rest ^= lowest
                # An edge inside a layer closes an odd cycle.
                if reached & layer:
                    return -1
                layer = reached & ~seen
                seen |= layer
            # The visited set identifies the component, whose best start fixes its group count.
            deepest[seen] = max(deepest.get(seen, 0), groups)
        return sum(deepest.values())
