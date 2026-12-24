import unittest

from helpers import load_solution, rng, timed

module = load_solution("0778-swim-in-rising-water.py")
solve = module.Solution().swimInWater


def brute(grid):
    n = len(grid)
    for time in range(n * n):
        reached = [(0, 0)] if grid[0][0] <= time else []
        for r, c in reached:
            for y, x in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                if 0 <= y < n and 0 <= x < n and grid[y][x] <= time and (y, x) not in reached:
                    reached.append((y, x))
        if (n - 1, n - 1) in reached:
            return time


class SwimInRisingWaterTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 2], [1, 3]]), 3)
        self.assertEqual(solve([[0, 1, 2, 3, 4], [24, 23, 22, 21, 5], [12, 13, 14, 15, 16], [11, 17, 18, 19, 20],
                                [10, 9, 8, 7, 6]]), 16)
        self.assertEqual(solve([[0]]), 0)

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(1, 5)
            values = random.sample(range(n * n), n * n)
            grid = [values[r * n:(r + 1) * n] for r in range(n)]
            self.assertEqual(solve(grid), brute(grid), grid)

    def test_large(self):
        grid = [list(range(r * 50, (r + 1) * 50)) for r in range(50)]
        result, seconds = timed(solve, grid)
        self.assertEqual(result, 2499)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
