import unittest

from helpers import load_solution, rng, timed

module = load_solution("2547-minimum-cost-to-split-an-array.py")
solve = module.Solution().minCost


def brute(nums, k):
    n, best = len(nums), float("inf")
    for cuts in range(1 << (n - 1)):
        parts, start = [], 0
        for i in range(1, n + 1):
            if i == n or cuts >> (i - 1) & 1:
                parts.append(nums[start:i])
                start = i
        best = min(best, sum(k + sum(part.count(x) > 1 for x in part) for part in parts))
    return best


class MinimumCostToSplitAnArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 1, 2, 1, 3, 3], 2), 8)
        self.assertEqual(solve([1, 2, 1, 2, 1], 2), 6)
        self.assertEqual(solve([1, 2, 1, 2, 1], 5), 10)

    def test_random(self):
        random = rng()
        for _ in range(400):
            n = random.randint(1, 9)
            nums = [random.randrange(random.randint(1, n)) for _ in range(n)]
            k = random.randint(1, 5)
            self.assertEqual(solve(nums, k), brute(nums, k))

    def test_large(self):
        result, seconds = timed(solve, [0] * 1000, 1)
        self.assertEqual(result, 1000)
        self.assertLess(seconds, 2)
        self.assertEqual(solve(list(range(1000)), 10**9), 10**9)


if __name__ == "__main__":
    unittest.main()
