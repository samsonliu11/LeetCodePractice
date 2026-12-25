import unittest

from helpers import load_solution

module = load_solution("0600-non-negative-integers-without-consecutive-ones.py")
solve = module.Solution().findIntegers


class NonNegativeIntegersWithoutConsecutiveOnesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(5), 5)
        self.assertEqual(solve(1), 2)
        self.assertEqual(solve(2), 3)

    def test_all_small(self):
        expected = 1
        for n in range(1, 5000):
            expected += "11" not in bin(n)
            self.assertEqual(solve(n), expected)

    def test_large(self):
        self.assertEqual(solve(10**9), 2178309)


if __name__ == "__main__":
    unittest.main()
