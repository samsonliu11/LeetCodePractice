# Time: O(2^n * n * (n + d^2)) for maximum degree d
# Space: O(2^n * n)
# Topic: Graph, Bitmask, Depth-First Search, Dynamic Programming
from collections import Counter


class Solution:
    def maxLen(self, n: int, edges: list[list[int]], label: str) -> int:
        near = [0] * n
        # ends[used * n + u]: bit set of the other ends v >= u of palindromes over the used nodes.
        ends = [0] * (n << n)
        for i in range(n):
            ends[(1 << i) * n + i] = 1 << i
        for u, v in edges:
            near[u] |= 1 << v
            near[v] |= 1 << u
            if label[u] == label[v]:
                ends[(1 << u | 1 << v) * n + min(u, v)] = 1 << max(u, v)
        same = [sum(1 << j for j in range(n) if label[j] == label[i]) for i in range(n)]
        limit = min(n, 2 * sum(copies // 2 for copies in Counter(label).values()) + 1)
        best = 1
        # Longer palindromes use a larger mask, so increasing order is enough.
        for used in range(1, 1 << n):
            for u in range(n):
                others = ends[used * n + u]
                if not others:
                    continue
                best = max(best, used.bit_count())
                if best == limit:
                    return best
                # All free nodes next to any possible other end.
                reach = 0
                while others:
                    reach |= near[(others & -others).bit_length() - 1]
                    others &= others - 1
                reach &= ~used
                left = near[u] & ~used
                while left:
                    bit = left & -left
                    left ^= bit
                    a = bit.bit_length() - 1
                    right = reach & same[a] & ~bit
                    while right:
                        other = right & -right
                        right ^= other
                        if bit < other:
                            ends[(used | bit | other) * n + a] |= other
                        else:
                            ends[(used | bit | other) * n + other.bit_length() - 1] |= bit
        return best
