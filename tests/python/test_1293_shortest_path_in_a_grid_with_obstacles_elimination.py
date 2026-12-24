import unittest

from helpers import load_solution, rng, timed

module = load_solution("1293-shortest-path-in-a-grid-with-obstacles-elimination.py")
solve = module.Solution().shortestPath


def brute(grid, k):
    """Bellman-Ford style table: fewest eliminations to reach each cell in exactly t steps."""
    rows, cols, far = len(grid), len(grid[0]), 10**9
    cost = {(0, 0): 0}
    for steps in range(rows * cols + 1):
        if cost.get((rows - 1, cols - 1), far) <= k:
            return steps
        following = {}
        for (r, c), used in cost.items():
            for y, x in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                if 0 <= y < rows and 0 <= x < cols:
                    following[y, x] = min(following.get((y, x), far), used + grid[y][x])
        cost = following
    return -1


class ShortestPathInAGridWithObstaclesEliminationTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 0, 0], [1, 1, 0], [0, 0, 0], [0, 1, 1], [0, 0, 0]], 1), 6)
        self.assertEqual(solve([[0, 1, 1], [1, 1, 1], [1, 0, 0]], 1), -1)
        self.assertEqual(solve([[0]], 1), 0)
        self.assertEqual(solve([[0, 0]], 1), 1)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            rows, cols, density = random.randint(1, 6), random.randint(1, 6), random.random()
            grid = [[int(random.random() < density) for _ in range(cols)] for _ in range(rows)]
            grid[0][0] = grid[-1][-1] = 0
            k = random.randint(1, rows * cols)
            self.assertEqual(solve(grid, k), brute(grid, k), (grid, k))

    def test_large(self):
        random = rng()
        # Serpentine walls make budget and distance trade off across the whole grid.
        walls = [[int(r % 2 and c != (39 if r % 4 == 1 else 0)) for c in range(40)] for r in range(39)] + [[0] * 40]
        noise = [[int(random.random() < 0.7) for _ in range(40)] for _ in range(40)]
        noise[0][0] = noise[-1][-1] = 0
        for grid in (walls, noise):
            for k in (1, 10, 30, 70):
                result, seconds = timed(solve, grid, k)
                self.assertEqual(result, brute(grid, k))
                self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
