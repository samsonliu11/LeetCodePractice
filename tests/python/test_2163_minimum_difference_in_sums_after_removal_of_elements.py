import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("2163-minimum-difference-in-sums-after-removal-of-elements.py")
solve = module.Solution().minimumDifference


def brute(nums):
    n = len(nums) // 3
    return min(sum(kept[:n]) - sum(kept[n:]) for kept in combinations(nums, 2 * n))


class MinimumDifferenceInSumsAfterRemovalOfElementsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 1, 2]), -1)
        self.assertEqual(solve([7, 9, 5, 8, 1, 3]), 1)

    def test_random(self):
        random = rng()
        for _ in range(1200):
            nums = [random.randint(1, random.choice((4, 10**5))) for _ in range(3 * random.randint(1, 4))]
            self.assertEqual(solve(nums), brute(nums), nums)

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, [10**5] * n + [1] * n + [10**5] * n)
        self.assertEqual(result, n - 10**5 * n)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
