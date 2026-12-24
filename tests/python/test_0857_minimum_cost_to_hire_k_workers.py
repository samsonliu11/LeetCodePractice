import unittest
from fractions import Fraction
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("0857-minimum-cost-to-hire-k-workers.py")
solve = module.Solution().mincostToHireWorkers


def brute(quality, wage, k):
    return min(sum(quality[i] for i in group) * max(Fraction(wage[i], quality[i]) for i in group)
               for group in combinations(range(len(quality)), k))


class MinimumCostToHireKWorkersTest(unittest.TestCase):
    def test_examples(self):
        self.assertAlmostEqual(solve([10, 20, 5], [70, 50, 30], 2), 105, 5)
        self.assertAlmostEqual(solve([3, 1, 10, 10, 1], [4, 8, 2, 2, 7], 3), 30.66667, 5)
        self.assertAlmostEqual(solve([1], [10000], 1), 10000, 5)

    def test_random(self):
        random = rng()
        for _ in range(1200):
            n, limit = random.randint(1, 7), random.choice((5, 10000))
            quality = [random.randint(1, limit) for _ in range(n)]
            wage = [random.randint(1, limit) for _ in range(n)]
            k = random.randint(1, n)
            self.assertAlmostEqual(solve(quality, wage, k), float(brute(quality, wage, k)), 5)

    def test_large(self):
        n = 10000
        result, seconds = timed(solve, [10000] * n, [10000] * n, n)
        self.assertAlmostEqual(result, 10**8, 5)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
