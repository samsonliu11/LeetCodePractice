import unittest

from helpers import load_solution, rng, timed

module = load_solution("3165-maximum-sum-of-subsequence-with-non-adjacent-elements.py")
solve = module.Solution().maximumSumSubsequence


def brute(nums, queries):
    nums, total = nums[:], 0
    for position, value in queries:
        nums[position] = value
        used = skipped = 0
        for x in nums:
            used, skipped = skipped + x, max(used, skipped)
        total += max(used, skipped)
    return total % (10**9 + 7)


class MaximumSumOfSubsequenceWithNonAdjacentElementsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 5, 9], [[1, -2], [0, -3]]), 21)
        self.assertEqual(solve([0, -1], [[0, -5]]), 0)

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(1, 10)
            nums = [random.randint(-9, 9) for _ in range(n)]
            queries = [[random.randrange(n), random.randint(-9, 9)] for _ in range(10)]
            self.assertEqual(solve(nums, queries), brute(nums, queries))

    def test_large(self):
        n = 50000
        result, seconds = timed(solve, [100000] * n, [[i, 99999] for i in range(n)])
        # Even positions drop first; odd positions keep the full 25000 houses until they drop too.
        odd_kept = [25000 - (i + 1) // 2 for i in range(n)]
        self.assertEqual(result, sum(25000 * 99999 + kept for kept in odd_kept) % (10**9 + 7))
        self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
