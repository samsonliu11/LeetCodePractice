import unittest
from fractions import Fraction

from helpers import load_solution, rng, timed

Solution = load_solution("2280-minimum-lines-to-represent-a-line-chart.py").Solution


def brute(prices):
    pts = sorted(prices)
    slopes = [Fraction(b[1] - a[1], b[0] - a[0]) for a, b in zip(pts, pts[1:])]
    return sum(1 for i, s in enumerate(slopes) if i == 0 or s != slopes[i - 1])


class TestMinimumLines(unittest.TestCase):
    def test_examples(self):
        prices = [[1, 7], [2, 6], [3, 5], [4, 4], [5, 4], [6, 3], [7, 2], [8, 1]]
        self.assertEqual(Solution().minimumLines(prices), 3)
        self.assertEqual(Solution().minimumLines([[3, 4], [1, 2], [7, 8], [2, 3]]), 1)

    def test_edge_cases(self):
        self.assertEqual(Solution().minimumLines([[1, 1]]), 0)
        self.assertEqual(Solution().minimumLines([[5, 1], [1, 10**9]]), 1)
        near = [[1, 1], [500000000, 499999999], [10**9, 10**9]]
        self.assertEqual(Solution().minimumLines(near), 2)
        big = [[1, 1], [2, 2], [10**9, 10**9]]
        self.assertEqual(Solution().minimumLines(big), 1)

    def test_random_against_brute(self):
        r = rng(2280)
        for _ in range(3000):
            n = r.randint(1, 12)
            days = r.sample(range(1, 30), n)
            if r.random() < 0.5:
                a, b = r.randint(-3, 3), r.randint(20, 40)
                prices = [[d, max(1, a * d + b + (r.random() < 0.2))] for d in days]
            else:
                prices = [[d, r.randint(1, 5)] for d in days]
            self.assertEqual(Solution().minimumLines([p[:] for p in prices]), brute(prices), prices)

    def test_max_constraints(self):
        r = rng(1)
        n = 10**5
        days = r.sample(range(1, 10**9), n)
        line = [[d, d] for d in days]
        zigzag = [[d, 1 + (i % 2)] for i, d in enumerate(range(1, n + 1))]

        def workload():
            return Solution().minimumLines(line), Solution().minimumLines(zigzag)

        (straight, zig), seconds = timed(workload)
        self.assertEqual(straight, 1)
        self.assertEqual(zig, n - 1)
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
