import unittest

from helpers import load_solution, rng, timed

module = load_solution("0378-kth-smallest-element-in-a-sorted-matrix.py")
solve = module.Solution().kthSmallest


class KthSmallestElementInASortedMatrixTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 5, 9], [10, 11, 13], [12, 13, 15]], 8), 13)
        self.assertEqual(solve([[-5]], 1), -5)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            n = random.randint(1, 5)
            limit = random.choice((3, 10**9))
            rows = [sorted(random.randint(-limit, limit) for _ in range(n)) for _ in range(n)]
            # Sorting every column of row-sorted data keeps the rows sorted.
            matrix = [list(row) for row in zip(*(sorted(column) for column in zip(*rows)))]
            k = random.randint(1, n * n)
            self.assertEqual(solve(matrix, k), sorted(sum(matrix, []))[k - 1])

    def test_large(self):
        n = 300
        matrix = [[(i + j) * 3000000 - 9 * 10**8 for j in range(n)] for i in range(n)]
        ordered = sorted(sum(matrix, []))
        for k in (1, n * n // 2, n * n):
            result, seconds = timed(solve, matrix, k)
            self.assertEqual(result, ordered[k - 1])
            self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
