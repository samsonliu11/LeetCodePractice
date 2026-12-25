import unittest

from helpers import load_solution, rng, timed

module = load_solution("3420-count-non-decreasing-subarrays-after-k-operations.py")
solve = module.Solution().countNonDecreasingSubarrays


class CountNonDecreasingSubarraysAfterKOperationsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([6, 3, 1, 2, 4, 4], 7), 17)
        self.assertEqual(solve([6, 3, 1, 3, 6], 4), 12)

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(1, 12)
            nums = [random.randint(1, 9) for _ in range(n)]
            k = random.randint(1, 25)
            expected = 0
            for i in range(n):
                top = cost = 0
                for x in nums[i:]:
                    top = max(top, x)
                    cost += top - x
                    expected += cost <= k
            self.assertEqual(solve(nums, k), expected)

    def test_large(self):
        _, seconds = timed(solve, [100000 - i for i in range(100000)], 10**9)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
