import unittest
from itertools import product
from math import gcd

from helpers import load_solution, rng, timed

module = load_solution("3336-find-the-number-of-subsequences-with-equal-gcd.py")
solve = module.Solution().subsequencePairCount


class FindTheNumberOfSubsequencesWithEqualGcdTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4]), 10)
        self.assertEqual(solve([10, 20, 30]), 2)
        self.assertEqual(solve([1, 1, 1, 1]), 50)

    def test_random(self):
        random = rng()
        for _ in range(200):
            nums = [random.randint(1, 24) for _ in range(random.randint(1, 7))]
            expected = 0
            for sides in product(range(3), repeat=len(nums)):
                a = gcd(*(x for x, side in zip(nums, sides) if side == 1))
                b = gcd(*(x for x, side in zip(nums, sides) if side == 2))
                expected += a == b > 0
            self.assertEqual(solve(nums), expected)

    def test_large(self):
        _, seconds = timed(solve, list(range(1, 201)))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
