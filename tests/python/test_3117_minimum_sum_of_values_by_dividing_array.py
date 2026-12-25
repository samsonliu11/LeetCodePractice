import unittest

from helpers import load_solution, rng, timed

module = load_solution("3117-minimum-sum-of-values-by-dividing-array.py")
solve = module.Solution().minimumValueSum


class MinimumSumOfValuesByDividingArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 4, 3, 3, 2], [0, 3, 3, 2]), 12)
        self.assertEqual(solve([2, 3, 5, 7, 7, 7, 5], [0, 7, 5]), 17)
        self.assertEqual(solve([1, 2, 3, 4], [2]), -1)

    def test_random(self):
        random = rng()
        possible = 0

        def split(i, j):
            if j == len(ands):
                return 0 if i == len(nums) else 10**9
            best, value = 10**9, -1
            for end in range(i, len(nums)):
                value &= nums[end]
                if value == ands[j]:
                    best = min(best, nums[end] + split(end + 1, j + 1))
            return best

        for _ in range(1500):
            nums = [random.randint(1, 7) for _ in range(random.randint(1, 7))]
            ands = [random.choice(nums) & random.choice(nums) for _ in range(random.randint(1, min(3, len(nums))))]
            expected = split(0, 0)
            possible += expected < 10**9
            self.assertEqual(solve(nums, ands), expected if expected < 10**9 else -1)
        self.assertGreater(possible, 200)

    def test_large(self):
        full = (1 << 16) - 1
        nums = [full ^ (1 << i % 16) for i in range(10000)]
        _, seconds = timed(solve, nums, [0] * 10)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
