# Time: O(m * n)
# Space: O(n)
# Topic: Dynamic Programming, Matrix
class Solution:
    def countPyramids(self, grid: list[list[int]]) -> int:
        return self.count(grid) + self.count(grid[::-1])

    def count(self, grid):
        total, heights = 0, [0] * len(grid[0])
        for row in reversed(grid):
            # The tallest pyramid rests on the smallest of the three below its apex.
            sides = zip([0] + heights, heights, heights[1:] + [0])
            heights = [min(below) + 1 if cell else 0 for cell, below in zip(row, sides)]
            total += sum(heights) - sum(row)
        return total
