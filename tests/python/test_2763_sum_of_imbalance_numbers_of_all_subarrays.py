import unittest

from helpers import load_solution, rng

module = load_solution("2763-sum-of-imbalance-numbers-of-all-subarrays.py")
solve = module.Solution().sumImbalanceNumbers


class SumOfImbalanceNumbersOfAllSubarraysTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 3, 1, 4]), 3)
        self.assertEqual(solve([1, 3, 3, 3, 5]), 8)

    def test_random(self):
        random = rng()
        for _ in range(400):
            n = random.randint(1, 12)
            nums = [random.randint(1, n) for _ in range(n)]
            expected = 0
            for i in range(n):
                for j in range(i, n):
                    part = sorted(nums[i:j + 1])
                    expected += sum(b - a > 1 for a, b in zip(part, part[1:]))
            self.assertEqual(solve(nums), expected)


if __name__ == "__main__":
    unittest.main()
