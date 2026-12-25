import unittest

from helpers import load_solution, rng, timed

module = load_solution("1793-maximum-score-of-a-good-subarray.py")
solve = module.Solution().maximumScore


def brute(nums, k):
    return max(min(nums[i:j + 1]) * (j - i + 1) for i in range(k + 1) for j in range(k, len(nums)))


class MaximumScoreOfAGoodSubarrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 4, 3, 7, 4, 5], 3), 15)
        self.assertEqual(solve([5, 5, 4, 5, 4, 1, 1, 1], 0), 20)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            nums = [random.randint(1, 12) for _ in range(random.randint(1, 12))]
            k = random.randrange(len(nums))
            self.assertEqual(solve(nums, k), brute(nums, k))

    def test_large(self):
        result, seconds = timed(solve, [2 * 10**4] * 10**5, 5 * 10**4)
        self.assertEqual(result, 2 * 10**9)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
