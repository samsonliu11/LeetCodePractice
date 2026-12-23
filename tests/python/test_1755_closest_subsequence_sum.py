import unittest

from helpers import load_solution, rng, timed

module = load_solution("1755-closest-subsequence-sum.py")
solve = module.Solution().minAbsDifference


def brute(nums, goal):
    sums = {0}
    for num in nums:
        sums |= {total + num for total in sums}
    return min(abs(total - goal) for total in sums)


class ClosestSubsequenceSumTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([5, -7, 3, 5], 6), 0)
        self.assertEqual(solve([7, -9, 15, -2], -5), 1)
        self.assertEqual(solve([1, 2, 3], -7), 7)
        self.assertEqual(solve([4], 1), 1)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            limit = random.choice((10, 10**7))
            nums = [random.randint(-limit, limit) for _ in range(random.randint(1, 10))]
            goal = random.randint(-3 * limit, 3 * limit)
            self.assertEqual(solve(nums, goal), brute(nums, goal))

    def test_large(self):
        # Even numbers can never reach an odd goal, so no early exit is possible.
        random = rng(1)
        nums = [2 * random.randint(-5 * 10**6, 5 * 10**6) for _ in range(40)]
        result, seconds = timed(solve, nums, 1)
        self.assertEqual(result, 1)
        self.assertLess(seconds, 6)
        self.assertEqual(solve([10**7] * 40, -(10**9)), 10**9)


if __name__ == "__main__":
    unittest.main()
