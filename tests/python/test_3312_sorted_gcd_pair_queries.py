import unittest
from math import gcd

from helpers import load_solution, rng, timed

module = load_solution("3312-sorted-gcd-pair-queries.py")
solve = module.Solution().gcdValues


class SortedGcdPairQueriesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 3, 4], [0, 2, 2]), [1, 2, 2])
        self.assertEqual(solve([4, 4, 2, 1], [5, 3, 1, 0]), [4, 2, 1, 1])
        self.assertEqual(solve([2, 2], [0, 0]), [2, 2])

    def test_random(self):
        random = rng()
        for _ in range(300):
            nums = [random.randint(1, 30) for _ in range(random.randint(2, 10))]
            gcds = sorted(gcd(a, b) for i, a in enumerate(nums) for b in nums[:i])
            self.assertEqual(solve(nums, list(range(len(gcds)))), gcds)

    def test_large(self):
        _, seconds = timed(solve, [1 + i % 50000 for i in range(100000)], list(range(100000)))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
