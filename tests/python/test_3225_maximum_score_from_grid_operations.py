import unittest
from itertools import product

from helpers import load_solution, rng

module = load_solution("3225-maximum-score-from-grid-operations.py")
solve = module.Solution().maximumScore


class MaximumScoreFromGridOperationsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 0, 0, 0, 0], [0, 0, 3, 0, 0], [0, 1, 0, 0, 0], [5, 0, 0, 3, 0], [0, 0, 0, 0, 2]]), 11)
        self.assertEqual(solve([[10, 9, 0, 0, 15], [7, 1, 0, 8, 0], [5, 20, 0, 11, 0], [0, 0, 0, 1, 2], [8, 12, 1, 10, 3]]), 94)

    def test_random(self):
        random = rng()
        for _ in range(150):
            n = random.randint(1, 4)
            grid = [[random.choice((0, 0, random.randint(1, 20))) for _ in range(n)] for _ in range(n)]
            expected = 0
            for heights in product(range(n + 1), repeat=n):
                padded = (0, *heights, 0)
                expected = max(expected, sum(grid[i][j] for j in range(n) for i in range(n)
                                             if padded[j + 1] <= i < max(padded[j], padded[j + 2])))
            self.assertEqual(solve(grid), expected)


if __name__ == "__main__":
    unittest.main()
