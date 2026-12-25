import unittest
from itertools import product

from helpers import load_solution, timed

module = load_solution("1659-maximize-grid-happiness.py")
solve = module.Solution().getMaxGridHappiness


def brute(m, n, introverts, extroverts):
    best = 0
    for cells in product((0, 1, 2), repeat=m * n):
        if cells.count(1) > introverts or cells.count(2) > extroverts:
            continue
        total = 0
        for i, kind in enumerate(cells):
            if kind:
                r, c = divmod(i, n)
                sides = ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1))
                around = sum(cells[y * n + x] > 0 for y, x in sides if 0 <= y < m and 0 <= x < n)
                total += 120 - 30 * around if kind == 1 else 40 + 20 * around
        best = max(best, total)
    return best


class MaximizeGridHappinessTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2, 3, 1, 2), 240)
        self.assertEqual(solve(3, 1, 2, 1), 260)
        self.assertEqual(solve(2, 2, 4, 0), 240)

    def test_small(self):
        for m, n in ((1, 1), (1, 4), (2, 2), (2, 3), (3, 2), (5, 1)):
            for introverts in range(min(m * n, 6) + 1):
                for extroverts in range(min(m * n, 6) + 1):
                    self.assertEqual(solve(m, n, introverts, extroverts),
                                     brute(m, n, introverts, extroverts))

    def test_large(self):
        result, seconds = timed(solve, 5, 5, 6, 6)
        self.assertGreaterEqual(result, 6 * 120 + 6 * 40)
        self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
