import unittest

from helpers import load_solution, rng, timed

module = load_solution("3171-find-subarray-with-bitwise-or-closest-to-k.py")
solve = module.Solution().minimumDifference


class FindSubarrayWithBitwiseOrClosestToKTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 4, 5], 3), 0)
        self.assertEqual(solve([1, 3, 1, 3], 2), 1)
        self.assertEqual(solve([1], 10), 9)

    def test_random(self):
        random = rng()
        for _ in range(500):
            nums = [random.randint(1, 60) for _ in range(random.randint(1, 12))]
            k = random.randint(1, 70)
            expected = 10**9
            for i in range(len(nums)):
                value = 0
                for x in nums[i:]:
                    value |= x
                    expected = min(expected, abs(k - value))
            self.assertEqual(solve(nums, k), expected)

    def test_large(self):
        _, seconds = timed(solve, [1 << (29 - i % 30) for i in range(100000)], 5)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
