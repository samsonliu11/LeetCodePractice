import unittest

from helpers import load_solution, rng

module = load_solution("3082-find-the-sum-of-the-power-of-all-subsequences.py")
solve = module.Solution().sumOfPower


class FindTheSumOfThePowerOfAllSubsequencesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3], 3), 6)
        self.assertEqual(solve([2, 3, 3], 5), 4)
        self.assertEqual(solve([1, 2, 3], 7), 0)

    def test_random(self):
        random = rng()
        for _ in range(400):
            nums = [random.randint(1, 6) for _ in range(random.randint(1, 8))]
            k = random.randint(1, 12)
            expected = sum(2 ** (len(nums) - mask.bit_count()) for mask in range(1 << len(nums))
                           if sum(x for i, x in enumerate(nums) if mask >> i & 1) == k)
            self.assertEqual(solve(nums, k), expected)


if __name__ == "__main__":
    unittest.main()
