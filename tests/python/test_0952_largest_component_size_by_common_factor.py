import unittest
from math import gcd

from helpers import load_solution, rng, timed

module = load_solution("0952-largest-component-size-by-common-factor.py")
solve = module.Solution().largestComponentSize


def brute(nums):
    best, left = 0, set(nums)
    while left:
        component = [left.pop()]
        for num in component:
            linked = {other for other in left if gcd(num, other) > 1}
            left -= linked
            component.extend(linked)
        best = max(best, len(component))
    return best


class LargestComponentSizeByCommonFactorTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([4, 6, 15, 35]), 4)
        self.assertEqual(solve([20, 50, 9, 63]), 2)
        self.assertEqual(solve([2, 3, 6, 7, 4, 12, 21, 39]), 8)
        self.assertEqual(solve([1]), 1)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            limit = random.choice((20, 60, 300))
            nums = random.sample(range(1, limit + 1), random.randint(1, 15))
            self.assertEqual(solve(nums), brute(nums), nums)

    def test_large(self):
        result, seconds = timed(solve, list(range(80001, 100001)))
        self.assertGreater(result, 10000)
        self.assertLess(seconds, 2)
        self.assertEqual(solve(list(range(2, 40001, 2))), 20000)


if __name__ == "__main__":
    unittest.main()
