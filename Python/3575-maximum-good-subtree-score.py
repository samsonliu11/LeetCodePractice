# Time: O(2^d * n log n) for d = 10 digits
# Space: O(2^d * n)
# Topic: Tree, Bitmask, Dynamic Programming, Heap
class Solution:
    def goodSubtreeSum(self, vals: list[int], par: list[int]) -> int:
        n = len(vals)
        children = [[] for _ in range(n)]
        for v in range(1, n):
            children[par[v]].append(v)
        order = [0]
        for v in order:
            order += children[v]
        # members[v]: usable (digit mask, value) pairs of the subtree.
        # tables[v]: best sum for each reachable set of used digits.
        members, tables, answer = [[] for _ in range(n)], [None] * n, 0
        for v in reversed(order):
            children[v].sort(key=lambda child: -len(members[child]))
            digits = str(vals[v])
            fresh = []
            if len(set(digits)) == len(digits):
                fresh.append((sum(1 << int(digit) for digit in digits), vals[v]))
            table = {0: 0}
            if children[v]:
                # Reuse the largest table and insert everything else one value at a time.
                heavy, *light = children[v]
                table, members[v] = tables[heavy], members[heavy]
                for child in light:
                    fresh += members[child]
            for mask, value in fresh:
                for used, total in list(table.items()):
                    if not used & mask and total + value > table.get(used | mask, 0):
                        table[used | mask] = total + value
            members[v] += fresh
            tables[v] = table
            answer += max(table.values())
            for child in children[v]:
                tables[child] = None
        return answer % 1_000_000_007
