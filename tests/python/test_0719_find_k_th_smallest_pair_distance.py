import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("0719-find-k-th-smallest-pair-distance.py")
solve = module.Solution().smallestDistancePair


class FindKThSmallestPairDistanceTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 1], 1), 0)
        self.assertEqual(solve([1, 1, 1], 2), 0)
        self.assertEqual(solve([1, 6, 1], 3), 5)

    def test_random(self):
        random = rng()
        for _ in range(1000):
            limit = random.choice((5, 10**6))
            nums = [random.randint(0, limit) for _ in range(random.randint(2, 9))]
            expected = sorted(abs(a - b) for a, b in combinations(nums, 2))
            k = random.randint(1, len(expected))
            self.assertEqual(solve(nums, k), expected[k - 1])

    def test_large(self):
        n = 10000
        for k, expected in ((1, 100), (n * (n - 1) // 2, 100 * (n - 1))):
            result, seconds = timed(solve, [100 * i for i in range(n)], k)
            self.assertEqual(result, expected)
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
