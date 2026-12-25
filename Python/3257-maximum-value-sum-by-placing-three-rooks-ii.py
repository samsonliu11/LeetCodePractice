# Time: O(m * n log n)
# Space: O(m + n)
# Topic: Greedy, Heap (Priority Queue), Matrix, Enumeration
from heapq import nlargest
from itertools import combinations


class Solution:
    def maximumValueSum(self, board: list[list[int]]) -> int:
        columns = [[] for _ in board[0]]
        for r, row in enumerate(board):
            # Two other rooks block at most two cells of a row, so its best three suffice.
            for c in nlargest(3, range(len(row)), key=row.__getitem__):
                columns[c].append((row[c], r, c))
        # Likewise per column. A cell now shares a line with at most four others.
        cells = nlargest(11, (cell for column in columns for cell in nlargest(3, column)))
        return max(a + b + c for (a, i, x), (b, j, y), (c, k, z) in combinations(cells, 3)
                   if i != j != k != i and x != y != z != x)
