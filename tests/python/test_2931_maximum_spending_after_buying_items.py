import unittest
from functools import cache

from helpers import load_solution, rng

module = load_solution("2931-maximum-spending-after-buying-items.py")
solve = module.Solution().maxSpending


class MaximumSpendingAfterBuyingItemsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[8, 5, 2], [6, 4, 1], [9, 7, 3]]), 285)
        self.assertEqual(solve([[10, 8, 6, 4, 2], [9, 7, 5, 3, 2]]), 386)

    def test_random(self):
        random = rng()
        for _ in range(200):
            m, n = random.randint(1, 3), random.randint(1, 4)
            values = [sorted((random.randint(1, 30) for _ in range(n)), reverse=True) for _ in range(m)]

            @cache
            def spend(left):
                day = m * n - sum(left) + 1
                return max((day * values[i][k - 1] + spend(left[:i] + (k - 1,) + left[i + 1:])
                            for i, k in enumerate(left) if k), default=0)

            self.assertEqual(solve(values), spend((n,) * m))


if __name__ == "__main__":
    unittest.main()
