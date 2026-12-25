import unittest
from math import gcd

from helpers import load_solution, rng, timed

module = load_solution("1799-maximize-score-after-n-operations.py")
solve = module.Solution().maxScore


def brute(nums, turn=1):
    if not nums:
        return 0
    return max(turn * gcd(nums[i], nums[j])
               + brute(nums[:j] + nums[j + 1:i] + nums[i + 1:], turn + 1)
               for i in range(len(nums)) for j in range(i))


class MaximizeScoreAfterNOperationsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2]), 1)
        self.assertEqual(solve([3, 4, 6, 8]), 11)
        self.assertEqual(solve([1, 2, 3, 4, 5, 6]), 14)

    def test_random(self):
        random = rng()
        for _ in range(150):
            nums = [random.randint(1, 60) for _ in range(2 * random.randint(1, 3))]
            self.assertEqual(solve(nums), brute(nums))

    def test_large(self):
        result, seconds = timed(solve, [10**6] * 14)
        self.assertEqual(result, 28 * 10**6)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
