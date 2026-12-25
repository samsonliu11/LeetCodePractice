import unittest
from functools import cache

from helpers import load_solution, rng

module = load_solution("4123-minimum-cost-to-delete-array.py")
solve = module.Solution().minCost


@cache
def brute(nums):
    if not nums:
        return 0
    return min((nums[i] + nums[j] + brute(nums[:i] + nums[j + 1:])
                for i in range(len(nums)) for j in range(i + 1, len(nums))), default=10**9)


class MinimumCostToDeleteArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, -7, 3, -5]), -7)
        self.assertEqual(solve([4, 0, -5, 2]), 1)
        self.assertEqual(solve([7, -8, 1]), 8)

    def test_random(self):
        random = rng()
        for _ in range(300):
            nums = [random.randint(-8, 8) for _ in range(random.randint(2, 7))]
            self.assertEqual(solve(nums), brute(tuple(nums)))


if __name__ == "__main__":
    unittest.main()
