# Time: O(m * n)
# Space: O(m * n)
# Topic: Prefix Sum, Hash Table, Matrix
class Solution:
    def canPartitionGrid(self, grid: list[list[int]]) -> bool:
        turned = list(zip(*grid))
        return any(map(self.cut, (grid, grid[::-1], turned, turned[::-1])))

    def cut(self, grid):
        # Horizontal cuts whose upper part has the surplus and may drop a cell.
        total, upper, seen = sum(map(sum, grid)), 0, set()
        for i, row in enumerate(grid[:-1]):
            upper += sum(row)
            seen.update(row)
            surplus = 2 * upper - total
            if surplus < 0:
                continue
            if len(row) == 1:
                removable = (grid[0][0], row[0])
            elif i == 0:
                removable = (row[0], row[-1])
            else:
                removable = seen
            if surplus == 0 or surplus in removable:
                return True
        return False
