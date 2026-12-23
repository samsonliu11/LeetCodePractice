import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("1547-minimum-cost-to-cut-a-stick.py")
solve = module.Solution().minCost


def brute(n, cuts):
    best = None
    for order in permutations(cuts):
        points, cost = [0, n], 0
        for cut in order:
            cost += min(p for p in points if p > cut) - max(p for p in points if p < cut)
            points.append(cut)
        best = cost if best is None else min(best, cost)
    return best


class MinimumCostToCutAStickTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(7, [1, 3, 4, 5]), 16)
        self.assertEqual(solve(9, [5, 6, 1, 4, 2]), 22)
        self.assertEqual(solve(2, [1]), 2)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(2, 20)
            cuts = random.sample(range(1, n), random.randint(1, min(n - 1, 5)))
            self.assertEqual(solve(n, cuts), brute(n, cuts))

    def test_large(self):
        # The first cut isolates 100 units; halving them gives 72 pieces at depth 7 and 28 at depth 6.
        result, seconds = timed(solve, 10**6, list(range(1, 101)))
        self.assertEqual(result, 10**6 + 72 * 7 + 28 * 6)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
