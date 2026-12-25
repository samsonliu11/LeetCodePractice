import unittest
from itertools import permutations

from helpers import load_solution, timed

module = load_solution("1866-number-of-ways-to-rearrange-sticks-with-k-sticks-visible.py")
solve = module.Solution().rearrangeSticks


class NumberOfWaysToRearrangeSticksWithKSticksVisibleTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, 2), 3)
        self.assertEqual(solve(5, 5), 1)
        self.assertEqual(solve(20, 11), 647427950)

    def test_small(self):
        for n in range(1, 8):
            count = [0] * (n + 1)
            for order in permutations(range(n)):
                count[sum(x == max(order[:i + 1]) for i, x in enumerate(order))] += 1
            for k in range(1, n + 1):
                self.assertEqual(solve(n, k), count[k])

    def test_large(self):
        _, seconds = timed(solve, 1000, 1000)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
