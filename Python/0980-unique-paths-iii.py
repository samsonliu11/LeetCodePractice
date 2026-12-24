# Time: O(c * 2^c) for c walkable cells
# Space: O(c * 2^c)
# Topic: Backtracking, Bitmask, Matrix
from functools import cache


class Solution:
    def uniquePathsIII(self, grid: list[list[int]]) -> int:
        cells = {(r, c): value for r, row in enumerate(grid) for c, value in enumerate(row) if value != -1}
        bits = {cell: 1 << i for i, cell in enumerate(cells)}
        neighbors = {
            bits[r, c]: [bits[other] for other in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)) if other in bits]
            for r, c in cells
        }
        start = next(bits[cell] for cell, value in cells.items() if value == 1)
        end = next(bits[cell] for cell, value in cells.items() if value == 2)

        # Different orders over the same cells share a state, so each suffix is counted once.
        @cache
        def walks(cell: int, unvisited: int) -> int:
            if cell == end:
                return int(unvisited == 0)
            return sum(walks(other, unvisited ^ other) for other in neighbors[cell] if unvisited & other)

        return walks(start, (1 << len(cells)) - 1 ^ start)
