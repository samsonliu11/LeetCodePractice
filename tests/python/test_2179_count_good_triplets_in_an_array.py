import unittest
from itertools import combinations
from math import comb

from helpers import load_solution, rng, timed

module = load_solution("2179-count-good-triplets-in-an-array.py")
solve = module.Solution().goodTriplets


def brute(nums1, nums2):
    ranks = [nums2.index(value) for value in nums1]
    return sum(a < b < c for a, b, c in combinations(ranks, 3))


class CountGoodTripletsInAnArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 0, 1, 3], [0, 1, 2, 3]), 1)
        self.assertEqual(solve([4, 0, 1, 3, 2], [4, 1, 0, 2, 3]), 4)

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(3, 10)
            nums1, nums2 = random.sample(range(n), n), random.sample(range(n), n)
            self.assertEqual(solve(nums1, nums2), brute(nums1, nums2), (nums1, nums2))

    def test_large(self):
        n = 10**5
        values = list(range(n))
        result, seconds = timed(solve, values, values)
        self.assertEqual(result, comb(n, 3))
        self.assertLess(seconds, 2)
        self.assertEqual(solve(values, values[::-1]), 0)


if __name__ == "__main__":
    unittest.main()
