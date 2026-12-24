import unittest
from math import prod

from helpers import load_solution, rng, timed

module = load_solution("1994-the-number-of-good-subsets.py")
solve = module.Solution().numberOfGoodSubsets


def brute(nums):
    good = 0
    for mask in range(1, 1 << len(nums)):
        product = prod(num for i, num in enumerate(nums) if mask >> i & 1)
        good += product > 1 and all(product % (d * d) for d in range(2, 30))
    return good


class TheNumberOfGoodSubsetsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4]), 6)
        self.assertEqual(solve([4, 2, 3, 15]), 5)
        self.assertEqual(solve([1]), 0)
        self.assertEqual(solve([4, 8, 9]), 0)

    def test_random(self):
        random = rng()
        for _ in range(400):
            limit = random.choice((6, 30))
            nums = [random.randint(1, limit) for _ in range(random.randint(1, 10))]
            self.assertEqual(solve(nums), brute(nums), nums)

    def test_large(self):
        mod = 10**9 + 7
        result, seconds = timed(solve, [1] * 50000 + [29] * 50000)
        self.assertEqual(result, 50000 * pow(2, 50000, mod) % mod)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
