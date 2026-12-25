# Time: O(m * n * (m + n))
# Space: O(m * n)
# Topic: Dynamic Programming, Memoization
from operator import add


class Solution:
    def sellingWood(self, m: int, n: int, prices: list[list[int]]) -> int:
        price = {(h, w): p for h, w, p in prices}
        # rows[h][w] and columns[w][h] both hold the best value of an h x w piece.
        rows = [[0] * (n + 1) for _ in range(m + 1)]
        columns = [[0] * (m + 1) for _ in range(n + 1)]
        for h in range(1, m + 1):
            row = rows[h]
            for w in range(1, n + 1):
                column = columns[w]
                best = price.get((h, w), 0)
                # A cut and its mirror image give the same two pieces.
                best = max(best, max(map(add, row[1:w // 2 + 1], row[w - 1:0:-1]), default=0))
                best = max(best, max(map(add, column[1:h // 2 + 1], column[h - 1:0:-1]), default=0))
                row[w] = column[h] = best
        return rows[m][n]
