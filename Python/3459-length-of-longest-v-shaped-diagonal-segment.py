# Time: O(n * m)
# Space: O(n * m)
# Topic: Dynamic Programming, Matrix
class Solution:
    def lenOfVDiagonal(self, grid: list[list[int]]) -> int:
        width = len(grid[0]) + 2
        # Flat copy with a border that matches nothing.
        cells = [9] * width
        for row in grid:
            cells += [9, *row, 9]
        cells += [9] * width
        # Diagonal steps in clockwise order.
        steps = (width + 1, width - 1, -width - 1, 1 - width)
        runs = []
        for step in steps:
            # run[p]: length of the alternation of 2 and 0 from p on in this direction.
            run = [1] * len(cells)
            order = range(width + 1, len(cells) - width - 1)
            for p in reversed(order) if step > 0 else order:
                if cells[p] != 1 and cells[p] + cells[p + step] == 2:
                    run[p] = run[p + step] + 1
            runs.append(run)
        starts = [p for p, value in enumerate(cells) if value == 1]
        best = 1 if starts else 0
        for step, turned in zip(steps, runs[1:] + runs[:1]):
            for start in starts:
                p, length, wanted = start + step, 1, 2
                while cells[p] == wanted:
                    # Turn here, or simply go on.
                    if length + turned[p] > best:
                        best = length + turned[p]
                    p, length, wanted = p + step, length + 1, 2 - wanted
        return best
