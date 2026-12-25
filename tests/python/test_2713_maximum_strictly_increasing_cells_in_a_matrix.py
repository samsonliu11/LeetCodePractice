import unittest
from functools import cache

from helpers import load_solution, rng

module = load_solution("2713-maximum-strictly-increasing-cells-in-a-matrix.py")
solve = module.Solution().maxIncreasingCells


class MaximumStrictlyIncreasingCellsInAMatrixTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[3, 1], [3, 4]]), 2)
        self.assertEqual(solve([[1, 1], [1, 1]]), 1)
        self.assertEqual(solve([[3, 1, 6], [-9, 5, 7]]), 4)

    def test_random(self):
        random = rng()
        for _ in range(300):
            m, n = random.randint(1, 5), random.randint(1, 5)
            mat = [[random.randint(-4, 4) for _ in range(n)] for _ in range(m)]

            @cache
            def walk(r, c):
                nexts = [(r, j) for j in range(n)] + [(i, c) for i in range(m)]
                return 1 + max((walk(i, j) for i, j in nexts if mat[i][j] > mat[r][c]), default=0)

            self.assertEqual(solve(mat), max(walk(r, c) for r in range(m) for c in range(n)))


if __name__ == "__main__":
    unittest.main()
