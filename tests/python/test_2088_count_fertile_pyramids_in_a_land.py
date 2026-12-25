import unittest

from helpers import load_solution, rng

module = load_solution("2088-count-fertile-pyramids-in-a-land.py")
solve = module.Solution().countPyramids


class CountFertilePyramidsInALandTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1, 1, 0], [1, 1, 1, 1]]), 2)
        self.assertEqual(solve([[1, 1, 1], [1, 1, 1]]), 2)
        self.assertEqual(solve([[1, 1, 1, 1, 0], [1, 1, 1, 1, 1], [1, 1, 1, 1, 1], [0, 1, 0, 0, 1]]), 13)

    def test_random(self):
        random = rng()
        for _ in range(300):
            m, n = random.randint(1, 7), random.randint(1, 7)
            grid = [[int(random.random() < 0.85) for _ in range(n)] for _ in range(m)]
            expected = 0
            for g in (grid, grid[::-1]):
                for r in range(m):
                    for c in range(n):
                        h = 0
                        while r + h < m and c - h >= 0 and c + h < n and all(g[r + h][c - h:c + h + 1]):
                            h += 1
                        expected += max(h - 1, 0)
            self.assertEqual(solve(grid), expected)


if __name__ == "__main__":
    unittest.main()
