# Time: O(mn * 2^(mn))
# Space: O(mn)
# Topic: Bit Manipulation, Enumeration
class Solution:
    def minFlips(self, mat: list[list[int]]) -> int:
        rows, cols = len(mat), len(mat[0])
        start = sum(mat[r][c] << r * cols + c for r in range(rows) for c in range(cols))
        effects = [sum(1 << y * cols + x
                       for y, x in ((r, c), (r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1))
                       if 0 <= y < rows and 0 <= x < cols)
                   for r in range(rows) for c in range(cols)]
        # Order is irrelevant and a repeated flip cancels, so a plan is a set of cells.
        best = -1
        for plan in range(1 << rows * cols):
            state = start
            for cell, effect in enumerate(effects):
                if plan >> cell & 1:
                    state ^= effect
            if state == 0 and (best < 0 or plan.bit_count() < best):
                best = plan.bit_count()
        return best
