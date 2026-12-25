import unittest
from itertools import product

from helpers import load_solution, timed

module = load_solution("1900-the-earliest-and-latest-rounds-where-players-compete.py")
solve = module.Solution().earliestAndLatest


def simulate(row, a, b):
    size = len(row)
    pairs = [(row[k], row[-1 - k]) for k in range(size // 2)]
    if (a, b) in pairs:
        return {1}
    found = set()
    middle = [row[size // 2]] if size % 2 else []
    for winners in product(*([p for p in pair if p in (a, b)] or pair for pair in pairs)):
        found |= {1 + r for r in simulate(sorted([*winners, *middle]), a, b)}
    return found


class TheEarliestAndLatestRoundsWherePlayersCompeteTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(11, 2, 4), [3, 4])
        self.assertEqual(solve(5, 1, 5), [1, 1])

    def test_all_small(self):
        for n in range(2, 11):
            for a in range(1, n + 1):
                for b in range(a + 1, n + 1):
                    found = simulate(list(range(1, n + 1)), a, b)
                    self.assertEqual(solve(n, a, b), [min(found), max(found)])

    def test_large(self):
        for a in range(1, 28):
            _, seconds = timed(solve, 28, a, 28 - a if 28 - a > a else 28)
            self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
