# Time: O(n^2)
# Space: O(n^2)
# Topic: Dynamic Programming, Prefix Sum, Two Pointers, Game Theory
from itertools import accumulate


class Solution:
    def stoneGameV(self, stoneValue: list[int]) -> int:
        n = len(stoneValue)
        sums = [0, *accumulate(stoneValue)]
        # suffix[r][l]: best over i >= l of sum(i..r) plus the score still won from i..r.
        suffix = [[0] * (n + 2) for _ in range(n)]
        best = 0
        for l in range(n - 1, -1, -1):
            # prefix[r]: the same over rows l..i with i <= r.
            prefix = [0] * n
            split = l
            for r in range(l, n):
                total = sums[r + 1] - sums[l]
                # split: number of leading stones, as an index, holding at most half the sum.
                while 2 * (sums[split + 1] - sums[l]) <= total:
                    split += 1
                left = sums[split] - sums[l]
                best = prefix[split - 1] if split > l else 0
                start = split if 2 * left == total else split + 1
                if start <= r:
                    best = max(best, suffix[r][start])
                prefix[r] = max(prefix[r - 1] if r > l else 0, best + total)
                suffix[r][l] = max(suffix[r][l + 1], best + total)
        return best
