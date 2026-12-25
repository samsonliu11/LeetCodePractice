import unittest

from helpers import load_solution, rng, timed

module = load_solution("3797-count-routes-to-climb-a-rectangular-grid.py")
solve = module.Solution().numberOfRoutes


class CountRoutesToClimbARectangularGridTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(['..', '#.'], 1), 2)
        self.assertEqual(solve(['..', '#.'], 2), 4)
        self.assertEqual(solve(['#'], 750), 0)
        self.assertEqual(solve(['..'], 1), 4)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n, m, d = random.randint(1, 4), random.randint(1, 4), random.randint(1, 4)
            grid = ["".join(random.choices(".#", (3, 1), k=m)) for _ in range(n)]

            def routes(r, c, moved):
                found = r == 0
                for i, j in [(r - 1, j) for j in range(m)] + ([] if moved else [(r, j) for j in range(m) if j != c]):
                    if i >= 0 and grid[i][j] == "." and (r - i) ** 2 + (c - j) ** 2 <= d * d:
                        found += routes(i, j, i == r)
                return found

            self.assertEqual(solve(grid, d), sum(routes(n - 1, c, False) for c in range(m) if grid[-1][c] == "."))

    def test_large(self):
        _, seconds = timed(solve, ["." * 750] * 750, 300)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
