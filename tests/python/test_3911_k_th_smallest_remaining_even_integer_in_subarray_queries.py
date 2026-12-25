import unittest

from helpers import load_solution, rng, timed

module = load_solution("3911-k-th-smallest-remaining-even-integer-in-subarray-queries.py")
solve = module.Solution().kthRemainingInteger


class KThSmallestRemainingEvenIntegerInSubarrayQueriesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 4, 7], [[0, 2, 1], [1, 1, 2], [0, 0, 3]]), [2, 6, 6])
        self.assertEqual(solve([2, 5, 8], [[0, 1, 2], [1, 2, 1], [0, 2, 4]]), [6, 2, 12])
        self.assertEqual(solve([3, 6], [[0, 1, 1], [1, 1, 3]]), [2, 8])

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(1, 10)
            nums = sorted(random.sample(range(1, 26), n))
            queries, expected = [], []
            for left in range(n):
                for right in range(left, n):
                    k = random.randint(1, 15)
                    gone = set(nums[left:right + 1])
                    queries.append([left, right, k])
                    expected.append([x for x in range(2, 80, 2) if x not in gone][k - 1])
            self.assertEqual(solve(nums, queries), expected)

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, list(range(2, 2 * n + 1, 2)), [[0, n - 1, 10**9]] * n)
        self.assertEqual(result[0], 2 * (10**9 + n))
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
