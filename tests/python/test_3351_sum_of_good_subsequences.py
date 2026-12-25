import unittest

from helpers import load_solution, rng

module = load_solution("3351-sum-of-good-subsequences.py")
solve = module.Solution().sumOfGoodSubsequences


class SumOfGoodSubsequencesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 1]), 14)
        self.assertEqual(solve([3, 4, 5]), 40)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(1, 10)
            nums = [random.randint(0, 4) for _ in range(n)]
            expected = 0
            for mask in range(1, 1 << n):
                part = [x for i, x in enumerate(nums) if mask >> i & 1]
                if all(abs(a - b) == 1 for a, b in zip(part, part[1:])):
                    expected += sum(part)
            self.assertEqual(solve(nums), expected)


if __name__ == "__main__":
    unittest.main()
