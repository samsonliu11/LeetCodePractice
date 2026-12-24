import unittest

from helpers import load_solution, rng, timed

module = load_solution("0329-longest-increasing-path-in-a-matrix.py")
solve = module.Solution().longestIncreasingPath


def brute(matrix):
    rows, cols = len(matrix), len(matrix[0])

    def walk(r, c):
        return 1 + max((walk(y, x) for y, x in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1))
                        if 0 <= y < rows and 0 <= x < cols and matrix[y][x] > matrix[r][c]), default=0)
    return max(walk(r, c) for r in range(rows) for c in range(cols))


class LongestIncreasingPathInAMatrixTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[9, 9, 4], [6, 6, 8], [2, 1, 1]]), 4)
        self.assertEqual(solve([[3, 4, 5], [3, 2, 6], [2, 2, 1]]), 4)
        self.assertEqual(solve([[1]]), 1)
        self.assertEqual(solve([[0, 2**31 - 1]]), 2)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            rows, cols, limit = random.randint(1, 5), random.randint(1, 5), random.choice((2, 9, 2**31 - 1))
            matrix = [[random.randint(0, limit) for _ in range(cols)] for _ in range(rows)]
            self.assertEqual(solve(matrix), brute(matrix), matrix)

    def test_large(self):
        # One snake through all 40000 cells would overflow naive recursion.
        snake = [list(range(r * 200, (r + 1) * 200))[::-1 if r % 2 else 1] for r in range(200)]
        result, seconds = timed(solve, snake)
        self.assertEqual(result, 40000)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
