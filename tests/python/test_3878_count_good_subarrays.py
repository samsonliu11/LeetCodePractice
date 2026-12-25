import unittest

from helpers import load_solution, rng, timed

module = load_solution("3878-count-good-subarrays.py")
solve = module.Solution().countGoodSubarrays


class CountGoodSubarraysTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([4, 2, 3]), 4)
        self.assertEqual(solve([1, 3, 1]), 6)

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(1, 12)
            nums = [random.randint(0, random.choice((3, 15))) for _ in range(n)]
            expected = 0
            for i in range(n):
                value = 0
                for j in range(i, n):
                    value |= nums[j]
                    expected += value in nums[i:j + 1]
            self.assertEqual(solve(nums), expected)

    def test_large(self):
        _, seconds = timed(solve, [1 << i % 29 for i in range(100000)])
        self.assertLess(seconds, 8)


if __name__ == "__main__":
    unittest.main()
