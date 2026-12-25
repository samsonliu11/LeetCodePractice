import unittest

from helpers import load_solution, rng, timed

module = load_solution("0891-sum-of-subsequence-widths.py")
solve = module.Solution().sumSubseqWidths


def brute(nums):
    total = 0
    for mask in range(1, 1 << len(nums)):
        chosen = [x for i, x in enumerate(nums) if mask >> i & 1]
        total += max(chosen) - min(chosen)
    return total


class SumOfSubsequenceWidthsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 1, 3]), 6)
        self.assertEqual(solve([2]), 0)

    def test_random(self):
        random = rng()
        for _ in range(300):
            nums = [random.randint(1, 9) for _ in range(random.randint(1, 8))]
            self.assertEqual(solve(nums), brute(nums) % (10**9 + 7))

    def test_large(self):
        self.assertEqual(solve([5] * 10**5), 0)
        _, seconds = timed(solve, list(range(1, 10**5 + 1)))
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
