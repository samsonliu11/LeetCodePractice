import unittest

from helpers import load_solution, rng, timed

module = load_solution("0239-sliding-window-maximum.py")
solve = module.Solution().maxSlidingWindow


class SlidingWindowMaximumTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, -1, -3, 5, 3, 6, 7], 3), [3, 3, 5, 5, 6, 7])
        self.assertEqual(solve([1], 1), [1])

    def test_random(self):
        random = rng()
        for _ in range(2000):
            nums = [random.randint(-4, 4) for _ in range(random.randint(1, 12))]
            k = random.randint(1, len(nums))
            expected = [max(nums[i:i + k]) for i in range(len(nums) - k + 1)]
            self.assertEqual(solve(nums, k), expected)

    def test_large(self):
        nums = list(range(10000, -10000, -1)) * 5
        result, seconds = timed(solve, nums, 50000)
        self.assertEqual(result, [10000] * 50001)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
