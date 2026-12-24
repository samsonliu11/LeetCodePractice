# Time: O(row * col * alpha(row * col))
# Space: O(row * col)
# Topic: Graph, Union-Find, Matrix
class Solution:
    def latestDayToCross(self, row: int, col: int, cells: list[list[int]]) -> int:
        width = col + 1
        top, bottom = 0, (row + 1) * width
        root = list(range(bottom + width + 1))
        land = [False] * len(root)
        # The rows above and below the grid act as the two shores.
        land[top] = land[bottom] = True

        def find(node: int) -> int:
            while root[node] != node:
                root[node] = root[root[node]]
                node = root[node]
            return node

        for day in range(len(cells) - 1, -1, -1):
            # Draining cells in reverse, the first connection marks the last crossable day.
            r, c = cells[day]
            cell = r * width + c
            land[cell] = True
            above = top if r == 1 else cell - width
            below = bottom if r == row else cell + width
            left = cell - 1 if c > 1 else cell
            right = cell + 1 if c < col else cell
            for other in (above, below, left, right):
                if land[other]:
                    root[find(cell)] = find(other)
            if find(top) == find(bottom):
                return day
        return 0
