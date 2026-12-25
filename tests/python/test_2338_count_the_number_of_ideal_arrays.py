import unittest
from math import comb

from helpers import load_solution, timed

module = load_solution("2338-count-the-number-of-ideal-arrays.py")
solve = module.Solution().idealArrays


def brute(n, top):
    ending = [0] + [1] * top
    for _ in range(n - 1):
        ending = [0] + [sum(ending[d] for d in range(1, v + 1) if v % d == 0) for v in range(1, top + 1)]
    return sum(ending) % (10**9 + 7)


class CountTheNumberOfIdealArraysTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2, 5), 10)
        self.assertEqual(solve(5, 3), 11)

    def test_small(self):
        for n in range(2, 9):
            for top in range(1, 41):
                self.assertEqual(solve(n, top), brute(n, top), (n, top))

    def test_large(self):
        result, seconds = timed(solve, 10**4, 10**4)
        self.assertLess(seconds, 1)
        self.assertEqual(solve(10**4, 1), 1)
        self.assertEqual(solve(10**4, 4), (1 + 2 * 10**4 + comb(10**4 + 1, 2)) % (10**9 + 7))
        self.assertEqual(result, 22940607)


if __name__ == "__main__":
    unittest.main()
