import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("2151-maximum-good-people-based-on-statements.py")
solve = module.Solution().maximumGood


class MaximumGoodPeopleBasedOnStatementsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[2, 1, 2], [1, 2, 2], [2, 0, 2]]), 2)
        self.assertEqual(solve([[2, 0], [0, 2]]), 1)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(2, 6)
            rows = [[2 if i == j else random.choice((0, 1, 1, 2, 2, 2)) for j in range(n)] for i in range(n)]
            expected = 0
            for good in product((0, 1), repeat=n):
                if all(not good[i] or rows[i][j] in (2, good[j]) for i in range(n) for j in range(n)):
                    expected = max(expected, sum(good))
            self.assertEqual(solve(rows), expected)

    def test_large(self):
        _, seconds = timed(solve, [[2 if i == j else j % 2 for j in range(15)] for i in range(15)])
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
