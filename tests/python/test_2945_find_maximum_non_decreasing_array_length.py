import unittest

from helpers import load_solution, rng

module = load_solution("2945-find-maximum-non-decreasing-array-length.py")
solve = module.Solution().findMaximumLength


class FindMaximumNonDecreasingArrayLengthTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([5, 2, 2]), 1)
        self.assertEqual(solve([1, 2, 3, 4]), 4)
        self.assertEqual(solve([4, 3, 2, 6]), 3)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(1, 10)
            nums = [random.randint(1, 9) for _ in range(n)]
            best = 0
            for cuts in range(1 << (n - 1)):
                parts = [nums[0]]
                for i in range(1, n):
                    if cuts >> (i - 1) & 1:
                        parts.append(nums[i])
                    else:
                        parts[-1] += nums[i]
                if parts == sorted(parts):
                    best = max(best, len(parts))
            self.assertEqual(solve(nums), best)


if __name__ == "__main__":
    unittest.main()
