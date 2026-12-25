# Time: O(n^2)
# Space: O(n)
# Topic: Dynamic Programming, Matrix
class Solution:
    def maxCollectedFruits(self, fruits: list[list[int]]) -> int:
        n = len(fruits)
        # n - 1 moves force the first child onto the diagonal; the others stay on their own sides.
        diagonal = sum(fruits[i][i] for i in range(n))
        return diagonal + self.descend(fruits) + self.descend(list(zip(*fruits)))

    def descend(self, grid):
        # Best walk from the top right corner that stays right of the diagonal.
        n = len(grid)
        best, first = [grid[0][n - 1]], n - 1
        for r in range(1, n - 1):
            start = max(r + 1, n - 1 - r)
            # best[i] belongs to column first + i; pad it to cover start - 1 .. n.
            reach = [-1] * (first - start + 1) + best[max(0, start - 1 - first):] + [-1]
            best = [x + max(a, b, c) for x, a, b, c in zip(grid[r][start:], reach, reach[1:], reach[2:])]
            first = start
        return best[-1]
