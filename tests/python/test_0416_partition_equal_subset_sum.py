import unittest

from helpers import load_solution, rng, timed

module = load_solution("0416-partition-equal-subset-sum.py")
solve = module.Solution().canPartition


class PartitionEqualSubsetSumTest(unittest.TestCase):
    def test_examples(self):
        self.assertTrue(solve([1, 5, 11, 5]))
        self.assertFalse(solve([1, 2, 3, 5]))
        self.assertFalse(solve([2]))

    def test_random(self):
        random = rng()
        for _ in range(1500):
            nums = [random.randint(1, random.choice((6, 100))) for _ in range(random.randint(1, 9))]
            sums = {0}
            for num in nums:
                sums |= {total + num for total in sums}
            self.assertEqual(solve(nums), sum(nums) / 2 in sums)

    def test_large(self):
        result, seconds = timed(solve, [100] * 199 + [98])
        self.assertFalse(result)
        self.assertLess(seconds, 1)
        self.assertTrue(solve([100] * 200))


if __name__ == "__main__":
    unittest.main()
