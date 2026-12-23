import unittest

from helpers import load_solution, rng, timed

module = load_solution("1438-longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit.py")
solve = module.Solution().longestSubarray


def brute(nums, limit):
    n = len(nums)
    return max(j - i for i in range(n) for j in range(i + 1, n + 1) if max(nums[i:j]) - min(nums[i:j]) <= limit)


class LongestContinuousSubarrayWithAbsoluteDiffLessThanOrEqualToLimitTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([8, 2, 4, 7], 4), 2)
        self.assertEqual(solve([10, 1, 2, 4, 7, 2], 5), 4)
        self.assertEqual(solve([4, 2, 2, 2, 4, 4, 2, 2], 0), 3)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            nums = [random.randint(1, 9) for _ in range(random.randint(1, 12))]
            limit = random.randint(0, 8)
            self.assertEqual(solve(nums, limit), brute(nums, limit))

    def test_large(self):
        for nums, limit, expected in (([5] * 100000, 0, 100000), (list(range(1, 100001)), 49999, 50000),
                                      ([1, 10**9] * 50000, 10**9 - 2, 1)):
            result, seconds = timed(solve, nums, limit)
            self.assertEqual(result, expected)
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
