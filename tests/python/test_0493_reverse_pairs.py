import unittest

from helpers import load_solution, rng, timed

module = load_solution("0493-reverse-pairs.py")
solve = module.Solution().reversePairs


class ReversePairsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 2, 3, 1]), 2)
        self.assertEqual(solve([2, 4, 3, 5, 1]), 3)

    def test_random(self):
        random = rng()
        for round_ in range(3000):
            low, high = (-6, 6) if round_ % 2 else (-2**31, 2**31 - 1)
            nums = [random.randint(low, high) for _ in range(random.randint(1, 15))]
            original = nums[:]
            expected = sum(nums[i] > 2 * nums[j] for j in range(len(nums)) for i in range(j))
            self.assertEqual(solve(nums), expected)
            self.assertEqual(nums, original)

    def test_large(self):
        n = 50000
        result, seconds = timed(solve, [2**31 - 1] * (n // 2) + [-(2**31)] * (n // 2))
        # Equal negative values also qualify, because v > 2v whenever v < 0.
        half = n // 2
        self.assertEqual(result, half * half + half * (half - 1) // 2)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
