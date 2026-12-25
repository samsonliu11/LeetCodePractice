import unittest
from itertools import combinations
from math import gcd

from helpers import load_solution, rng, timed

module = load_solution("3605-minimum-stability-factor-of-array.py")
solve = module.Solution().minStable


class MinimumStabilityFactorOfArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 5, 10], 1), 1)
        self.assertEqual(solve([2, 6, 8], 2), 1)
        self.assertEqual(solve([2, 4, 9, 6], 1), 2)

    def test_random(self):
        random = rng()

        def factor(nums):
            best = 0
            for i in range(len(nums)):
                common = 0
                for j in range(i, len(nums)):
                    common = gcd(common, nums[j])
                    if common > 1:
                        best = max(best, j - i + 1)
            return best

        for _ in range(300):
            n = random.randint(1, 8)
            nums = [random.choice((1, 2, 3, 4, 6, 6, 9, 12, 5, 10)) for _ in range(n)]
            changes = random.randint(0, n)
            expected = min(factor([1 if i in chosen else x for i, x in enumerate(nums)])
                           for chosen in combinations(range(n), changes))
            self.assertEqual(solve(nums, changes), expected)

    def test_large(self):
        _, seconds = timed(solve, [2**(1 + i % 29) for i in range(100000)], 5)
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
