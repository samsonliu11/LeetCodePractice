import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("3806-maximum-bitwise-and-after-increment-operations.py")
solve = module.Solution().maximumAND


class MaximumBitwiseAndAfterIncrementOperationsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 1, 2], 8, 2), 6)
        self.assertEqual(solve([1, 2, 8, 4], 7, 3), 4)
        self.assertEqual(solve([1, 1], 3, 2), 2)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(1, 4)
            nums = [random.randint(1, 12) for _ in range(n)]
            k, m = random.randint(1, 6), random.randint(1, n)
            expected = 0
            for extra in product(range(k + 1), repeat=n):
                if sum(extra) <= k:
                    raised = [x + e for x, e in zip(nums, extra)]
                    for mask in range(1 << n):
                        if mask.bit_count() == m:
                            value = -1
                            for i in range(n):
                                if mask >> i & 1:
                                    value &= raised[i]
                            expected = max(expected, value)
            self.assertEqual(solve(nums, k, m), expected)

    def test_large(self):
        _, seconds = timed(solve, [10**9 - 20011 * i for i in range(49000)], 10**9, 20000)
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
