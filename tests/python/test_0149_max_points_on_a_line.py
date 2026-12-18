import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0149-max-points-on-a-line.py").Solution


def brute(points):
    n = len(points)
    if n <= 2:
        return n
    best = 2
    for i in range(n):
        for j in range(i + 1, n):
            (x1, y1), (x2, y2) = points[i], points[j]
            cnt = sum((x2 - x1) * (y - y1) == (y2 - y1) * (x - x1) for x, y in points)
            best = max(best, cnt)
    return best


class TestMaxPointsOnALine(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().maxPoints([[1, 1], [2, 2], [3, 3]]), 3)
        self.assertEqual(Solution().maxPoints([[1, 1], [3, 2], [5, 3], [4, 1], [2, 3], [1, 4]]), 4)

    def test_edge_cases(self):
        self.assertEqual(Solution().maxPoints([[0, 0]]), 1)
        self.assertEqual(Solution().maxPoints([[0, 0], [5, -3]]), 2)
        self.assertEqual(Solution().maxPoints([[0, 0], [0, 1], [0, -7], [1, 1]]), 3)
        self.assertEqual(Solution().maxPoints([[1, 0], [-3, 0], [9, 0], [0, 5]]), 3)
        self.assertEqual(Solution().maxPoints([[10000, 10000], [-10000, -10000], [0, 0], [1, 2]]), 3)

    def test_random_against_brute(self):
        r = rng(149)
        for _ in range(500):
            pts = set()
            n = r.randint(1, 12)
            while len(pts) < n:
                pts.add((r.randint(-4, 4), r.randint(-4, 4)))
            points = [list(p) for p in pts]
            self.assertEqual(Solution().maxPoints(points), brute(points), points)

    def test_max_constraints(self):
        r = rng(1490)
        pts = set()
        while len(pts) < 300:
            pts.add((r.randint(-10 ** 4, 10 ** 4), r.randint(-10 ** 4, 10 ** 4)))
        points = [list(p) for p in pts]

        def workload():
            return [Solution().maxPoints(points) for _ in range(10)]

        out, seconds = timed(workload)
        self.assertGreaterEqual(out[0], 2)
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
