import unittest
from statistics import median_low

from helpers import load_solution, rng, timed

module = load_solution("3762-minimum-operations-to-equalize-subarrays.py")
solve = module.Solution().minOperations


class MinimumOperationsToEqualizeSubarraysTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 4, 7], 3, [[0, 1], [0, 2]]), [1, 2])
        self.assertEqual(solve([1, 2, 4], 2, [[0, 2], [0, 0], [1, 2]]), [-1, 0, 1])

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n, k = random.randint(1, 10), random.randint(1, 4)
            base = random.randint(1, k)
            nums = [base + k * random.randint(0, 8) + (random.random() < 0.1) for _ in range(n)]
            queries, expected = [], []
            for left in range(n):
                for right in range(left, n):
                    part = nums[left:right + 1]
                    queries.append([left, right])
                    if len({x % k for x in part}) > 1:
                        expected.append(-1)
                    else:
                        expected.append(sum(abs(x - median_low(part)) for x in part) // k)
            self.assertEqual(solve(nums, k, queries), expected)

    def test_large(self):
        random, n = rng(1), 40000
        nums = [random.randint(1, 10**9) for _ in range(n)]
        _, seconds = timed(solve, nums, 1, [[i // 4, n - 1 - i // 4] for i in range(n)])
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
