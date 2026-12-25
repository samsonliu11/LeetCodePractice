import unittest
from math import gcd

from helpers import load_solution, rng, timed

module = load_solution("3671-sum-of-beautiful-subsequences.py")
solve = module.Solution().totalBeauty


class SumOfBeautifulSubsequencesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3]), 10)
        self.assertEqual(solve([4, 6]), 12)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(1, 9)
            nums = [random.randint(1, 24) for _ in range(n)]
            expected = 0
            for mask in range(1, 1 << n):
                part = [x for i, x in enumerate(nums) if mask >> i & 1]
                if all(a < b for a, b in zip(part, part[1:])):
                    expected += gcd(*part)
            self.assertEqual(solve(nums), expected)

    def test_large(self):
        random = rng()
        smooth = [x for x in range(1, 70001) if x % 12 == 0]
        nums = [random.choice(smooth) for _ in range(10000)]
        _, seconds = timed(solve, nums)
        self.assertLess(seconds, 8)


if __name__ == "__main__":
    unittest.main()
