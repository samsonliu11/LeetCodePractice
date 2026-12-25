import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("3505-minimum-operations-to-make-elements-within-k-subarrays-equal.py")
solve = module.Solution().minOperations


class MinimumOperationsToMakeElementsWithinKSubarraysEqualTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([5, -2, 1, 3, 7, 3, 6, 4, -1], 3, 2), 8)
        self.assertEqual(solve([9, -2, -2, -2, 1, 5], 2, 2), 3)

    def test_random(self):
        random = rng()
        for _ in range(800):
            n = random.randint(2, 11)
            x = random.randint(2, n)
            k = random.randint(1, n // x)
            nums = [random.randint(-6, 6) for _ in range(n)]

            def cost(i):
                part = sorted(nums[i:i + x])
                return sum(abs(v - part[x // 2]) for v in part)

            expected = min(sum(map(cost, starts)) for starts in combinations(range(n - x + 1), k)
                           if all(b - a >= x for a, b in zip(starts, starts[1:])))
            self.assertEqual(solve(nums, x, k), expected)

    def test_large(self):
        random = rng()
        nums = [random.randint(-10**6, 10**6) for _ in range(100000)]
        for x, k in ((2, 15), (6666, 15), (50000, 2)):
            _, seconds = timed(solve, nums, x, k)
            self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
