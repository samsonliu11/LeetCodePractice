# Time: O(p + n^2 * n / w) for p pairs, n values and word size w
# Space: O(n^2 / w)
# Topic: Tree, Graph, Greedy
class Solution:
    def checkWays(self, pairs: list[list[int]]) -> int:
        # related[v]: v together with all its ancestors and descendants, as a bit set.
        related = {}
        for x, y in pairs:
            related[x] = related.get(x, 1 << x) | 1 << y
            related[y] = related.get(y, 1 << y) | 1 << x
        degree = {v: group.bit_count() for v, group in related.items()}
        order = sorted(related, key=degree.get, reverse=True)
        if degree[order[0]] != len(order):
            return 0

        ways = 1
        for i, v in enumerate(order[1:], 1):
            # Ancestors relate to at least as much, so the parent is the least related among them.
            parent = next(u for u in reversed(order[:i]) if related[v] >> u & 1)
            if related[v] & ~related[parent]:
                return 0
            # Equal degrees mean equal groups, and then the two may trade places.
            if degree[v] == degree[parent]:
                ways = 2
        return ways
