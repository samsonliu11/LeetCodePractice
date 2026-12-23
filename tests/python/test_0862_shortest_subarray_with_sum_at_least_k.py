import unittest

from helpers import load_solution, rng, timed

module = load_solution("0862-shortest-subarray-with-sum-at-least-k.py")
solve = module.Solution().shortestSubarray


def brute(nums, k):
    n = len(nums)
    return min((j - i for i in range(n) for j in range(i + 1, n + 1) if sum(nums[i:j]) >= k), default=-1)


class ShortestSubarrayWithSumAtLeastKTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1], 1), 1)
        self.assertEqual(solve([1, 2], 4), -1)
        self.assertEqual(solve([2, -1, 2], 3), 3)

    def test_random(self):
        random = rng()
        for _ in range(4000):
            nums = [random.randint(-5, 6) for _ in range(random.randint(1, 12))]
            k = random.randint(1, 15)
            self.assertEqual(solve(nums, k), brute(nums, k))

    def test_large(self):
        for nums, k, expected in (([10**5] * 100000, 10**9, 10000), ([1] * 100000, 100001, -1),
                                  ([-(10**5)] * 100000, 1, -1)):
            result, seconds = timed(solve, nums, k)
            self.assertEqual(result, expected)
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
