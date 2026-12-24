import unittest
from itertools import product

from helpers import load_solution, timed

module = load_solution("0552-student-attendance-record-ii.py")
solve = module.Solution().checkRecord


def brute(n):
    return sum(r.count("A") < 2 and "LLL" not in r for r in map("".join, product("ALP", repeat=n)))


def by_absence(n):
    """Places the single absence between two independent late-restricted halves."""
    free = [1, 2, 4]
    while len(free) <= n:
        free.append(free[-1] + free[-2] + free[-3])
    return (free[n] + sum(free[i] * free[n - 1 - i] for i in range(n))) % (10**9 + 7)


class StudentAttendanceRecordIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual([solve(2), solve(1), solve(10101)], [8, 3, 183236316])

    def test_small(self):
        for n in range(1, 10):
            self.assertEqual(solve(n), brute(n))

    def test_against_closed_split(self):
        for n in (10, 33, 100, 777):
            self.assertEqual(solve(n), by_absence(n))

    def test_large(self):
        self.assertLess(timed(solve, 100000)[1], 1)


if __name__ == "__main__":
    unittest.main()
