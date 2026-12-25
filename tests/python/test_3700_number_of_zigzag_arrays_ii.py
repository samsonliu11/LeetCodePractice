import unittest
from itertools import product

from helpers import load_solution, timed

module = load_solution("3700-number-of-zigzag-arrays-ii.py")
solve = module.Solution().zigZagArrays


class NumberOfZigzagArraysIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, 4, 5), 2)
        self.assertEqual(solve(3, 1, 3), 10)

    def test_small(self):
        for n in range(3, 7):
            for m in range(2, 6):
                expected = sum(all((b - a) * (c - b) < 0 for a, b, c in zip(t, t[1:], t[2:]))
                               for t in product(range(m), repeat=n))
                self.assertEqual(solve(n, 10, 9 + m), expected)

    def test_large(self):
        _, seconds = timed(solve, 10**9 - 1, 1, 75)
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
