# Time: O(s * c) for s reachable edge multisets and c simple cycles on six letters
# Space: O(s)
# Topic: Backtracking, Memoization, Graph
from collections import Counter
from functools import lru_cache


class Solution:
    def kSimilarity(self, s1: str, s2: str) -> int:
        # Every mismatch is an edge from the present letter to the wanted one. A cycle of m
        # edges takes m - 1 swaps, so the goal is a split into as many cycles as possible.
        edges = Counter((a, b) for a, b in zip(s1, s2) if a != b)
        swaps = 0
        for a, b in list(edges):
            # Two-cycles can always be split off without losing a cycle elsewhere.
            pairs = min(edges[a, b], edges[b, a]) if a < b else 0
            edges[a, b] -= pairs
            edges[b, a] -= pairs
            swaps += pairs

        def cycles(left: Counter, path: list[str]):
            """Simple cycles that extend the path back to its first letter."""
            for a, b in list(left):
                if a == path[-1] and left[a, b]:
                    if b == path[0]:
                        yield [*path, b]
                    elif b not in path:
                        yield from cycles(left, [*path, b])

        @lru_cache(None)
        def most(state: tuple) -> int:
            if not state:
                return 0
            left, best = Counter(dict(state)), 0
            for cycle in cycles(left, list(state[0][0])):
                rest = left - Counter(zip(cycle, cycle[1:]))
                best = max(best, 1 + most(tuple(sorted(rest.items()))))
            return best

        left = +edges
        return swaps + sum(left.values()) - most(tuple(sorted(left.items())))
