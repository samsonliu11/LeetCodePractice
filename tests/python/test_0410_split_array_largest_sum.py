import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("0410-split-array-largest-sum.py")
solve = module.Solution().splitArray


def brute(nums, k):
    n = len(nums)
    return min(max(sum(nums[a:b]) for a, b in zip((0, *cuts), (*cuts, n))) for cuts in combinations(range(1, n), k - 1))


class SplitArrayLargestSumTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([7, 2, 5, 10, 8], 2), 18)
        self.assertEqual(solve([1, 2, 3, 4, 5], 2), 9)
        self.assertEqual(solve([0], 1), 0)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            nums = [random.randint(0, random.choice((0, 3, 10**6))) for _ in range(random.randint(1, 9))]
            k = random.randint(1, len(nums))
            self.assertEqual(solve(nums, k), brute(nums, k), (nums, k))

    def test_large(self):
        result, seconds = timed(solve, [10**6] * 1000, 50)
        self.assertEqual(result, 20 * 10**6)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
