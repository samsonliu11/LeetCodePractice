import unittest
from statistics import median

from helpers import load_solution, rng, timed

module = load_solution("0480-sliding-window-median.py")
solve = module.Solution().medianSlidingWindow


class SlidingWindowMedianTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, -1, -3, 5, 3, 6, 7], 3), [1, -1, -1, 3, 5, 6])
        self.assertEqual(solve([1, 2, 3, 4, 2, 3, 1, 4, 2], 3), [2, 3, 3, 3, 2, 3, 2])

    def test_random(self):
        random = rng()
        for round_ in range(4000):
            low, high = (-3, 3) if round_ % 2 else (-2**31, 2**31 - 1)
            nums = [random.randint(low, high) for _ in range(random.randint(1, 16))]
            k = random.randint(1, len(nums))
            expected = [median(nums[i:i + k]) for i in range(len(nums) - k + 1)]
            self.assertEqual(solve(nums, k), expected)

    def test_large(self):
        random = rng(1)
        cases = [list(range(100000)), list(range(100000, 0, -1)), [7] * 100000,
                 [random.randint(-2**31, 2**31 - 1) for _ in range(100000)]]
        for nums in cases:
            result, seconds = timed(solve, nums, 50000)
            self.assertEqual(len(result), 50001)
            self.assertEqual(result[-1], median(nums[-50000:]))
            self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
