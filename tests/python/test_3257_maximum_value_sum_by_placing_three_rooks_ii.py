import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("3257-maximum-value-sum-by-placing-three-rooks-ii.py")
solve = module.Solution().maximumValueSum


class MaximumValueSumByPlacingThreeRooksIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[-3, 1, 1, 1], [-3, 1, -3, 1], [-3, 2, 1, 1]]), 4)
        self.assertEqual(solve([[1, 2, 3], [4, 5, 6], [7, 8, 9]]), 15)
        self.assertEqual(solve([[1, 1, 1], [1, 1, 1], [1, 1, 1]]), 3)

    def test_random(self):
        random = rng()
        for _ in range(400):
            m, n = random.randint(3, 6), random.randint(3, 6)
            spread = random.choice((3, 100))
            board = [[random.randint(-spread, spread) for _ in range(n)] for _ in range(m)]
            best_rows = [(board[i], board[j], board[k]) for i in range(m) for j in range(i) for k in range(j)]
            expected = max(p[x] + q[y] + s[z] for p, q, s in best_rows for x, y, z in permutations(range(n), 3))
            self.assertEqual(solve(board), expected)

    def test_large(self):
        _, seconds = timed(solve, [[(i * j * 7919) % 1000003 for j in range(500)] for i in range(500)])
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
