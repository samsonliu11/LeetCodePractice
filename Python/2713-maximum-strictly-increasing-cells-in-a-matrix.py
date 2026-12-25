# Time: O(m * n log(m * n))
# Space: O(m * n)
# Topic: Dynamic Programming, Sorting, Matrix, Hash Table
from collections import defaultdict


class Solution:
    def maxIncreasingCells(self, mat: list[list[int]]) -> int:
        cells = defaultdict(list)
        for r, row in enumerate(mat):
            for c, value in enumerate(row):
                cells[value].append((r, c))
        # Longest walks so far that end in each row and column.
        rows, columns = [0] * len(mat), [0] * len(mat[0])
        for value in sorted(cells):
            # Equal cells must not build on each other, so all are read before any is written.
            lengths = [(r, c, max(rows[r], columns[c]) + 1) for r, c in cells[value]]
            for r, c, length in lengths:
                rows[r] = max(rows[r], length)
                columns[c] = max(columns[c], length)
        return max(rows)
