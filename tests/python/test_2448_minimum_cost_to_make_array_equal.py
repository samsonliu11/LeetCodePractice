import unittest

from helpers import load_solution, rng

module = load_solution("2448-minimum-cost-to-make-array-equal.py")
solve = module.Solution().minCost


class MinimumCostToMakeArrayEqualTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 5, 2], [2, 3, 1, 14]), 8)
        self.assertEqual(solve([2, 2, 2, 2, 2], [4, 2, 8, 1, 3]), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 8)
            nums, cost = ([random.randint(1, 12) for _ in range(n)] for _ in range(2))
            expected = min(sum(abs(x - y) * c for x, c in zip(nums, cost)) for y in range(1, 13))
            self.assertEqual(solve(nums, cost), expected)


if __name__ == "__main__":
    unittest.main()
