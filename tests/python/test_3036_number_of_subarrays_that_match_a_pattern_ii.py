import unittest

from helpers import load_solution, rng, timed

module = load_solution("3036-number-of-subarrays-that-match-a-pattern-ii.py")
solve = module.Solution().countMatchingSubarrays


class NumberOfSubarraysThatMatchAPatternIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4, 5, 6], [1, 1]), 4)
        self.assertEqual(solve([1, 4, 4, 1, 3, 5, 5, 3], [1, 0, -1]), 2)

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(2, 14)
            nums = [random.randint(1, 3) for _ in range(n)]
            m = random.randint(1, min(4, n - 1))
            pattern = [random.randint(-1, 1) for _ in range(m)]
            signs = [(b > a) - (b < a) for a, b in zip(nums, nums[1:])]
            self.assertEqual(solve(nums, pattern), sum(signs[i:i + m] == pattern for i in range(n - m)))

    def test_large(self):
        result, seconds = timed(solve, [7] * 1000000, [0] * 500000)
        self.assertEqual(result, 500000)
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
