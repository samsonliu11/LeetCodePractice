import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("2435-paths-in-matrix-whose-sum-is-divisible-by-k.py")
solve = module.Solution().numberOfPaths


class PathsInMatrixWhoseSumIsDivisibleByKTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[5, 2, 4], [3, 0, 5], [0, 7, 2]], 3), 2)
        self.assertEqual(solve([[0, 0]], 5), 1)
        self.assertEqual(solve([[7, 3, 4, 9], [2, 3, 6, 2], [2, 3, 7, 0]], 1), 10)

    def test_random(self):
        random = rng()
        for _ in range(300):
            m, n, k = random.randint(1, 5), random.randint(1, 5), random.randint(1, 6)
            grid = [[random.randint(0, 9) for _ in range(n)] for _ in range(m)]
            expected = 0
            for downs in combinations(range(m + n - 2), m - 1):
                r = c = 0
                total = grid[0][0]
                for step in range(m + n - 2):
                    r, c = (r + 1, c) if step in downs else (r, c + 1)
                    total += grid[r][c]
                expected += total % k == 0
            self.assertEqual(solve(grid, k), expected)

    def test_large(self):
        _, seconds = timed(solve, [[i % 101 for i in range(250)] for _ in range(200)], 50)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
