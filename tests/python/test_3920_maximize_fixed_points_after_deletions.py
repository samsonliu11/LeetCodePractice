import unittest

from helpers import load_solution, rng

module = load_solution("3920-maximize-fixed-points-after-deletions.py")
solve = module.Solution().maxFixedPoints


class MaximizeFixedPointsAfterDeletionsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([0, 2, 1]), 2)
        self.assertEqual(solve([3, 1, 2]), 2)
        self.assertEqual(solve([1, 0, 1, 2]), 3)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 9)
            nums = [random.randint(0, random.choice((4, 9))) for _ in range(n)]
            expected = 0
            for mask in range(1 << n):
                rest = [x for i, x in enumerate(nums) if mask >> i & 1]
                expected = max(expected, sum(i == x for i, x in enumerate(rest)))
            self.assertEqual(solve(nums), expected)


if __name__ == "__main__":
    unittest.main()
