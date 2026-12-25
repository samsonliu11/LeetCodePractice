# Time: O(m * n)
# Space: O(m * n)
# Topic: Depth-First Search, Matrix, Graph
class Solution:
    def minDays(self, grid: list[list[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        land = [(r, c) for r in range(rows) for c in range(cols) if grid[r][c]]
        if len(land) < 2:
            return len(land)
        order, low, cut = {land[0]: 0}, {land[0]: 0}, False

        def around(cell):
            r, c = cell
            return iter([(r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)])

        stack, root_children = [(land[0], None, around(land[0]))], 0
        while stack:
            cell, parent, neighbours = stack[-1]
            for other in neighbours:
                r, c = other
                if other == parent or not (0 <= r < rows and 0 <= c < cols and grid[r][c]):
                    continue
                if other in order:
                    low[cell] = min(low[cell], order[other])
                    continue
                order[other] = low[other] = len(order)
                stack.append((other, cell, around(other)))
                break
            else:
                stack.pop()
                if len(stack) == 1:
                    root_children += 1
                elif stack:
                    # Nothing below cell climbs above parent, so removing parent splits the island.
                    cut |= low[cell] >= order[parent]
                if stack:
                    low[parent] = min(low[parent], low[cell])
        if len(order) < len(land):
            return 0
        return 1 if cut or root_children > 1 else 2
