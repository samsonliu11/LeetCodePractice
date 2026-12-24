import unittest

from helpers import load_solution, rng, timed

module = load_solution("2444-count-subarrays-with-fixed-bounds.py")
solve = module.Solution().countSubarrays


def brute(nums, low, high):
    n = len(nums)
    return sum(min(nums[i:j]) == low and max(nums[i:j]) == high for i in range(n) for j in range(i + 1, n + 1))


class CountSubarraysWithFixedBoundsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 5, 2, 7, 5], 1, 5), 2)
        self.assertEqual(solve([1, 1, 1, 1], 1, 1), 10)
        self.assertEqual(solve([1, 2], 5, 1), 0)

    def test_random(self):
        random = rng()
        for _ in range(4000):
            nums = [random.randint(1, 5) for _ in range(random.randint(2, 15))]
            low, high = random.randint(1, 5), random.randint(1, 5)
            self.assertEqual(solve(nums, low, high), brute(nums, low, high), (nums, low, high))

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, [7] * n, 7, 7)
        self.assertEqual(result, n * (n + 1) // 2)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
