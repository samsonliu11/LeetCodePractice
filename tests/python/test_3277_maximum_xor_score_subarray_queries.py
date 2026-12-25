import unittest

from helpers import load_solution, rng, timed

module = load_solution("3277-maximum-xor-score-subarray-queries.py")
solve = module.Solution().maximumSubarrayXor


class MaximumXorScoreSubarrayQueriesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 8, 4, 32, 16, 1], [[0, 2], [1, 4], [0, 5]]), [12, 60, 60])
        self.assertEqual(solve([0, 7, 3, 2, 8, 5, 1], [[0, 3], [1, 5], [2, 4], [2, 6], [5, 6]]), [7, 14, 11, 14, 5])

    def test_random(self):
        random = rng()

        def score(part):
            while len(part) > 1:
                part = [a ^ b for a, b in zip(part, part[1:])]
            return part[0]

        for _ in range(100):
            n = random.randint(1, 9)
            nums = [random.randint(0, 2**31 - 1) for _ in range(n)]
            queries = [sorted((random.randrange(n), random.randrange(n))) for _ in range(8)]
            expected = [max(score(nums[i:j + 1]) for i in range(l, r + 1) for j in range(i, r + 1)) for l, r in queries]
            self.assertEqual(solve(nums, queries), expected)

    def test_large(self):
        _, seconds = timed(solve, list(range(2000)), [[i % 1000, 1000 + i % 999] for i in range(100000)])
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
