import unittest

from helpers import load_solution, rng, timed

module = load_solution("1463-cherry-pickup-ii.py")
solve = module.Solution().cherryPickup


def brute(grid):
    cols = len(grid[0])

    def walk(r, a, b):
        if not (0 <= a < cols and 0 <= b < cols):
            return float("-inf")
        here = sum(grid[r][c] for c in {a, b})
        if r == len(grid) - 1:
            return here
        return here + max(walk(r + 1, a + i, b + j) for i in (-1, 0, 1) for j in (-1, 0, 1))

    return walk(0, 0, cols - 1)


class CherryPickupIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[3, 1, 1], [2, 5, 1], [1, 5, 5], [2, 1, 1]]), 24)
        self.assertEqual(
            solve([[1, 0, 0, 0, 0, 0, 1], [2, 0, 0, 0, 0, 3, 0], [2, 0, 9, 0, 0, 0, 0], [0, 3, 0, 5, 4, 0, 0], [1, 0, 2, 3, 0, 0, 6]]),
            28,
        )

    def test_random(self):
        random = rng()
        for _ in range(200):
            rows, cols = random.randint(2, 4), random.randint(2, 5)
            grid = [[random.randint(0, 9) for _ in range(cols)] for _ in range(rows)]
            self.assertEqual(solve(grid), brute(grid), grid)

    def test_large(self):
        result, seconds = timed(solve, [[100] * 70 for _ in range(70)])
        self.assertEqual(result, 14000)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
