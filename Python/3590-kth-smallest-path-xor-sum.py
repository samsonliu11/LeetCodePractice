# Time: O(n log^2 n + n * s) for s the cost of shifting a sorted list
# Space: O(n)
# Topic: Tree, Sorting, Binary Search, Bit Manipulation
from bisect import bisect_left


class Solution:
    def kthSmallest(self, par: list[int], vals: list[int], queries: list[list[int]]) -> list[int]:
        n = len(par)
        children = [[] for _ in range(n)]
        for v in range(1, n):
            children[par[v]].append(v)
        path, order = vals[:], [0]
        for v in order:
            for child in children[v]:
                path[child] ^= path[v]
                order.append(child)
        asked = [[] for _ in range(n)]
        for i, (v, _) in enumerate(queries):
            asked[v].append(i)
        answer = [-1] * len(queries)
        # sums[v]: sorted distinct path sums of the subtree, handed over to the parent.
        sums = [[] for _ in range(n)]
        for v in reversed(order):
            merged, extra = sums[v], [path[v]]
            for child in children[v]:
                other = sums[child]
                if len(other) > len(merged):
                    merged, other = other, merged
                extra += other
                sums[child] = None
            if 8 * len(extra) > len(merged):
                merged = sorted({*merged, *extra})
            else:
                for value in extra:
                    i = bisect_left(merged, value)
                    if i == len(merged) or merged[i] != value:
                        merged.insert(i, value)
            sums[v] = merged
            for i in asked[v]:
                k = queries[i][1]
                if k <= len(merged):
                    answer[i] = merged[k - 1]
        return answer
