import unittest
from itertools import combinations, permutations

from helpers import load_solution, timed

module = load_solution("2552-count-increasing-quadruplets.py")
solve = module.Solution().countQuadruplets


class CountIncreasingQuadrupletsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 2, 4, 5]), 2)
        self.assertEqual(solve([1, 2, 3, 4]), 0)

    def test_small(self):
        for n in range(4, 8):
            for nums in permutations(range(1, n + 1)):
                expected = sum(a < c < b < d for a, b, c, d in combinations(nums, 4))
                self.assertEqual(solve(list(nums)), expected)

    def test_large(self):
        # Swapped neighbours: each of the 1000 inversions needs a smaller value before and a larger after.
        nums = [v + 1 if v % 2 else v - 1 for v in range(1, 2001)]
        result, seconds = timed(solve, nums)
        self.assertEqual(result, sum(2 * b * (1998 - 2 * b) for b in range(1000)))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
