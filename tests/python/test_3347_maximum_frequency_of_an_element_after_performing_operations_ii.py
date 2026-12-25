import unittest

from helpers import load_solution, rng

module = load_solution("3347-maximum-frequency-of-an-element-after-performing-operations-ii.py")
solve = module.Solution().maxFrequency


class MaximumFrequencyOfAnElementAfterPerformingOperationsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 4, 5], 1, 2), 2)
        self.assertEqual(solve([5, 11, 20, 20], 5, 1), 2)

    def test_random(self):
        random = rng()
        for _ in range(800):
            n = random.randint(1, 9)
            nums = [random.randint(1, 15) for _ in range(n)]
            k, operations = random.randint(0, 5), random.randint(0, n)
            expected = max(min(sum(abs(x - goal) <= k for x in nums), nums.count(goal) + operations)
                           for goal in range(-5, 22))
            self.assertEqual(solve(nums, k, operations), expected)


if __name__ == "__main__":
    unittest.main()
