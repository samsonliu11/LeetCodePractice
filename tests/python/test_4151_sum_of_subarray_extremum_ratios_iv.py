import unittest

from helpers import load_solution, rng, timed

module = load_solution("4151-sum-of-subarray-extremum-ratios-iv.py")
solve = module.Solution().extremumRatioSum


class SumOfSubarrayExtremumRatiosIvTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 5, 3]), 8)
        self.assertEqual(solve([2, 10]), 7)
        self.assertEqual(solve([1]), 1)

    def test_random(self):
        random = rng()
        for _ in range(400):
            n = random.randint(1, 12)
            nums = random.sample(range(1, random.choice((13, 60)) + 1), n)
            expected = sum(max(nums[i:j]) // min(nums[i:j]) for i in range(n) for j in range(i + 1, n + 1))
            self.assertEqual(solve(nums), expected)

    def test_large(self):
        random = rng()
        nums = random.sample(range(1, 100001), 100000)
        _, seconds = timed(solve, nums)
        self.assertLess(seconds, 12)
        _, seconds = timed(solve, sorted(nums))
        self.assertLess(seconds, 12)


if __name__ == "__main__":
    unittest.main()
