import unittest

from helpers import load_solution, rng, timed

module = load_solution("4051-count-subarrays-with-distant-sums.py")
solve = module.Solution().distantSubarrays


class CountSubarraysWithDistantSumsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 1], 4, 1), 5)
        self.assertEqual(solve([2, -1, 3], 2, 2), 2)
        self.assertEqual(solve([-3, 1, 2], 0, 3), 2)

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(1, 12)
            nums = [random.randint(-5, 5) for _ in range(n)]
            goal, k = random.randint(-8, 8), random.randint(0, 9)
            expected = sum(abs(sum(nums[i:j]) - goal) >= k for i in range(n) for j in range(i + 1, n + 1))
            self.assertEqual(solve(nums, goal, k), expected)

    def test_large(self):
        random = rng()
        _, seconds = timed(solve, [random.randint(-10**9, 10**9) for _ in range(100000)], 5, 10**9)
        self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
