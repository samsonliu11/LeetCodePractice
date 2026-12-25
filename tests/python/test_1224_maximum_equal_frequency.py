import unittest
from collections import Counter

from helpers import load_solution, rng, timed

module = load_solution("1224-maximum-equal-frequency.py")
solve = module.Solution().maxEqualFreq


def brute(nums):
    return max(size for size in range(1, len(nums) + 1)
               if any(len(set(Counter(nums[:i] + nums[i + 1:size]).values())) <= 1
                      for i in range(size)))


class MaximumEqualFrequencyTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 2, 1, 1, 5, 3, 3, 5]), 7)
        self.assertEqual(solve([1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5]), 13)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            top = random.randint(1, 5)
            nums = [random.randint(1, top) for _ in range(random.randint(2, 14))]
            self.assertEqual(solve(nums), brute(nums), nums)

    def test_large(self):
        self.assertEqual(solve([7] * 10**5), 10**5)
        result, seconds = timed(solve, list(range(1, 10**5 + 1)))
        self.assertEqual(result, 10**5)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
