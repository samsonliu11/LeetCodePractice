import unittest
from fractions import Fraction
from itertools import combinations

from helpers import load_solution, rng, timed

Solution = load_solution("0805-split-array-with-same-average.py").Solution


def brute(nums):
    n = len(nums)
    avg = Fraction(sum(nums), n)
    for size in range(1, n):
        for combo in combinations(nums, size):
            if Fraction(sum(combo), size) == avg:
                return True
    return False


class TestSplitArrayWithSameAverage(unittest.TestCase):
    def test_examples(self):
        self.assertTrue(Solution().splitArraySameAverage([1, 2, 3, 4, 5, 6, 7, 8]))
        self.assertFalse(Solution().splitArraySameAverage([3, 1]))

    def test_edge_cases(self):
        self.assertFalse(Solution().splitArraySameAverage([5]))
        self.assertTrue(Solution().splitArraySameAverage([0, 0]))
        self.assertTrue(Solution().splitArraySameAverage([4, 4, 4]))
        self.assertFalse(Solution().splitArraySameAverage([1, 2]))
        self.assertTrue(Solution().splitArraySameAverage([18, 0, 16, 2]))

    def test_random_against_brute(self):
        r = rng(805)
        for _ in range(600):
            nums = [r.randint(0, 12) for _ in range(r.randint(1, 10))]
            self.assertEqual(Solution().splitArraySameAverage(nums), brute(nums), nums)

    def test_max_constraints(self):
        r = rng(8050)
        cases = [[r.randint(0, 10 ** 4) for _ in range(30)] for _ in range(5)]
        cases.append([10 ** 4] * 29 + [1])

        out, seconds = timed(lambda: [Solution().splitArraySameAverage(c) for c in cases])
        self.assertFalse(out[-1])
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
