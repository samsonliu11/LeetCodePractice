import unittest
from functools import cache

from helpers import load_solution, rng, timed

module = load_solution("1000-minimum-cost-to-merge-stones.py")
solve = module.Solution().mergeStones


def brute(stones, k):
    @cache
    def search(piles):
        if len(piles) == 1:
            return 0
        costs = []
        for i in range(len(piles) - k + 1):
            merged = sum(piles[i:i + k])
            rest = search(piles[:i] + (merged,) + piles[i + k:])
            if rest >= 0:
                costs.append(rest + merged)
        return min(costs, default=-1)

    return search(tuple(stones))


class MinimumCostToMergeStonesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 2, 4, 1], 2), 20)
        self.assertEqual(solve([3, 2, 4, 1], 3), -1)
        self.assertEqual(solve([3, 5, 1, 2, 6], 3), 25)
        self.assertEqual(solve([9], 30), 0)

    def test_random(self):
        random = rng()
        for _ in range(400):
            stones = [random.randint(1, 20) for _ in range(random.randint(1, 9))]
            k = random.randint(2, 5)
            self.assertEqual(solve(stones, k), brute(stones, k))

    def test_large(self):
        self.assertEqual(solve([100] * 30, 30), 3000)
        result, seconds = timed(solve, [100] * 30, 2)
        # Balanced merging: 2 leaves at depth 4 and 28 at depth 5.
        self.assertEqual(result, 100 * (2 * 4 + 28 * 5))
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
