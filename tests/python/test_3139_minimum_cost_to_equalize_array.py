import unittest
from functools import cache

from helpers import load_solution, rng

module = load_solution("3139-minimum-cost-to-equalize-array.py")
solve = module.Solution().minCostToEqualizeArray


class MinimumCostToEqualizeArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([4, 1], 5, 2), 15)
        self.assertEqual(solve([2, 3, 3, 3, 5], 2, 1), 6)
        self.assertEqual(solve([3, 5, 3], 1, 3), 4)

    def test_random(self):
        random = rng()

        @cache
        def level(deficits, cost1, cost2):
            # Cheapest way to clear the deficits, largest ones first in pairs.
            deficits = tuple(sorted((d for d in deficits if d), reverse=True))
            if not deficits:
                return 0
            single = cost1 + level((deficits[0] - 1,) + deficits[1:], cost1, cost2)
            if len(deficits) == 1:
                return single
            return min(single, cost2 + level((deficits[0] - 1, deficits[1] - 1) + deficits[2:], cost1, cost2))

        for _ in range(250):
            nums = [random.randint(1, 6) for _ in range(random.randint(1, 5))]
            cost1, cost2 = random.randint(1, 9), random.randint(1, 9)
            expected = min(level(tuple(goal - x for x in nums), cost1, cost2) for goal in range(max(nums), 16))
            self.assertEqual(solve(nums, cost1, cost2), expected)


if __name__ == "__main__":
    unittest.main()
