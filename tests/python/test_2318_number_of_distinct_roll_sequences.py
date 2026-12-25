import unittest
from itertools import product
from math import gcd

from helpers import load_solution, timed

module = load_solution("2318-number-of-distinct-roll-sequences.py")
solve = module.Solution().distinctSequences


def brute(n):
    return sum(all(gcd(a, b) == 1 for a, b in zip(rolls, rolls[1:]))
               and all(a != b for gap in (1, 2) for a, b in zip(rolls, rolls[gap:]))
               for rolls in product(range(1, 7), repeat=n))


class NumberOfDistinctRollSequencesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(4), 184)
        self.assertEqual(solve(2), 22)

    def test_all_small(self):
        for n in range(1, 8):
            self.assertEqual(solve(n), brute(n))

    def test_large(self):
        result, seconds = timed(solve, 10**4)
        self.assertTrue(0 <= result < 10**9 + 7)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
