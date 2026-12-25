import unittest

from helpers import load_solution, rng

module = load_solution("2025-maximum-number-of-ways-to-partition-an-array.py")
solve = module.Solution().waysToPartition


class MaximumNumberOfWaysToPartitionAnArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, -1, 2], 3), 1)
        self.assertEqual(solve([0, 0, 0], 1), 2)
        self.assertEqual(solve([22, 4, -25, -20, -15, 15, -16, 7, 19, -10, 0, -13, -14], -33), 4)

    def test_random(self):
        random = rng()

        def ways(nums):
            return sum(sum(nums[:i]) == sum(nums[i:]) for i in range(1, len(nums)))

        for _ in range(800):
            nums = [random.randint(-3, 3) for _ in range(random.randint(2, 10))]
            k = random.randint(-4, 4)
            expected = max([ways(nums)] + [ways(nums[:i] + [k] + nums[i + 1:]) for i in range(len(nums))])
            self.assertEqual(solve(nums, k), expected)


if __name__ == "__main__":
    unittest.main()
