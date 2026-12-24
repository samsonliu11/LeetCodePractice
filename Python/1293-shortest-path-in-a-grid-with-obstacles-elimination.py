# Time: O(m * n * min(k, m + n))
# Space: O(m * n)
# Topic: Breadth-First Search, Matrix
class Solution:
    def shortestPath(self, grid: list[list[int]], k: int) -> int:
        rows, cols = len(grid), len(grid[0])
        shortest = rows + cols - 2
        # A monotone path meets at most rows + cols - 3 obstacles before the free corner.
        if k >= shortest - 1:
            return shortest
        width = cols + 1
        blocked = [2 * k + 2] * width
        cells = blocked + [cell for row in grid for cell in (*row, 2 * k + 2)] + blocked
        start, target = width, width + (rows - 1) * width + cols - 1
        # A later arrival is useful only with strictly more eliminations left at the cell.
        left = [-1] * len(cells)
        left[start] = k
        layer = [start]
        steps = 0
        while layer:
            steps += 1
            following = []
            for cell, budget in [(cell, left[cell]) for cell in layer]:
                for after in (cell + 1, cell - 1, cell + width, cell - width):
                    remaining = budget - cells[after]
                    if remaining > left[after]:
                        if after == target:
                            return steps
                        left[after] = remaining
                        following.append(after)
            layer = following
        return -1
