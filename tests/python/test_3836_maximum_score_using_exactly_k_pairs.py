import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("3836-maximum-score-using-exactly-k-pairs.py")
solve = module.Solution().maxScore


class MaximumScoreUsingExactlyKPairsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 2], [4, 5, 1], 2), 22)
        self.assertEqual(solve([-2, 0, 5], [-3, 4, -1, 2], 2), 26)
        self.assertEqual(solve([-3, -2], [1, 2], 2), -7)

    def test_random(self):
        random = rng()
        for _ in range(300):
            a, b = ([random.randint(-6, 6) for _ in range(random.randint(1, 6))] for _ in range(2))
            k = random.randint(1, min(len(a), len(b)))
            expected = max(sum(x * y for x, y in zip(p, q)) for p in combinations(a, k) for q in combinations(b, k))
            self.assertEqual(solve(a, b, k), expected)

    def test_large(self):
        _, seconds = timed(solve, list(range(-50, 50)), list(range(100)), 100)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
