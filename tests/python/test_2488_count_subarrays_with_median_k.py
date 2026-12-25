import unittest

from helpers import load_solution, rng

module = load_solution("2488-count-subarrays-with-median-k.py")
solve = module.Solution().countSubarrays


class CountSubarraysWithMedianKTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 2, 1, 4, 5], 4), 3)
        self.assertEqual(solve([2, 3, 1], 3), 1)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 10)
            nums, k = random.sample(range(1, n + 1), n), random.randint(1, n)
            expected = sum(sorted(nums[i:j + 1])[(j - i) // 2] == k for i in range(n) for j in range(i, n))
            self.assertEqual(solve(nums, k), expected)


if __name__ == "__main__":
    unittest.main()
