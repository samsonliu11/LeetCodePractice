import unittest
from itertools import combinations

from helpers import load_solution, timed

module = load_solution("3426-manhattan-distances-of-all-arrangements-of-pieces.py")
solve = module.Solution().distanceSum


class ManhattanDistancesOfAllArrangementsOfPiecesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2, 2, 2), 8)
        self.assertEqual(solve(1, 4, 3), 20)

    def test_small(self):
        for m in range(1, 5):
            for n in range(1, 5):
                cells = [(i, j) for i in range(m) for j in range(n)]
                for k in range(2, min(5, m * n) + 1):
                    expected = sum(abs(a - c) + abs(b - d) for chosen in combinations(cells, k)
                                   for (a, b), (c, d) in combinations(chosen, 2))
                    self.assertEqual(solve(m, n, k), expected)

    def test_large(self):
        _, seconds = timed(solve, 100, 1000, 50000)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
