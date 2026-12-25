import unittest

from helpers import load_solution, rng, timed

module = load_solution("2577-minimum-time-to-visit-a-cell-in-a-grid.py")
solve = module.Solution().minimumTime


def brute(grid):
    """Advance the set of occupiable cells second by second."""
    rows, cols = len(grid), len(grid[0])
    here = {(0, 0)}
    for time in range(1, max(map(max, grid)) + rows * cols + 3):
        here = {(r + dr, c + dc) for r, c in here for dr, dc in ((0, 1), (1, 0), (0, -1), (-1, 0))
                if 0 <= r + dr < rows and 0 <= c + dc < cols and grid[r + dr][c + dc] <= time}
        if (rows - 1, cols - 1) in here:
            return time
    return -1


class MinimumTimeToVisitACellInAGridTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1, 3, 2], [5, 1, 2, 5], [4, 3, 8, 6]]), 7)
        self.assertEqual(solve([[0, 2, 4], [3, 2, 1], [1, 0, 4]]), -1)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            rows, cols, top = random.randint(2, 5), random.randint(2, 5), random.randint(1, 12)
            grid = [[random.randint(0, top) for _ in range(cols)] for _ in range(rows)]
            grid[0][0] = 0
            self.assertEqual(solve(grid), brute(grid), grid)

    def test_large(self):
        random = rng()
        grid = [[random.randint(0, 10**5) for _ in range(316)] for _ in range(316)]
        grid[0][0] = grid[0][1] = 0
        result, seconds = timed(solve, grid)
        self.assertGreaterEqual(result, grid[-1][-1])
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
