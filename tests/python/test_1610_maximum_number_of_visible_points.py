import math
import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("1610-maximum-number-of-visible-points.py").Solution


def brute(points, angle, location):
    lx, ly = location
    same = sum(1 for x, y in points if (x, y) == (lx, ly))
    others = [(x - lx, y - ly) for x, y in points if (x, y) != (lx, ly)]
    best = 0
    for sx, sy in others:
        start = math.atan2(sy, sx)
        count = 0
        for dx, dy in others:
            diff = math.degrees(math.atan2(dy, dx) - start) % 360.0
            if diff > 360.0 - 1e-9:
                diff = 0.0
            if diff <= angle + 1e-9:
                count += 1
        best = max(best, count)
    return same + best


class TestVisiblePoints(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().visiblePoints([[2, 1], [2, 2], [3, 3]], 90, [1, 1]), 3)
        self.assertEqual(Solution().visiblePoints([[2, 1], [2, 2], [3, 4], [1, 1]], 90, [1, 1]), 4)
        self.assertEqual(Solution().visiblePoints([[1, 0], [2, 1]], 13, [1, 1]), 1)

    def test_edge_cases(self):
        self.assertEqual(Solution().visiblePoints([[1, 1], [1, 1]], 0, [1, 1]), 2)
        self.assertEqual(Solution().visiblePoints([[0, 1], [2, 1]], 180, [1, 1]), 2)
        self.assertEqual(Solution().visiblePoints([[0, 1], [2, 1]], 179, [1, 1]), 1)
        self.assertEqual(Solution().visiblePoints([[0, 0], [2, 2], [3, 3]], 0, [1, 1]), 2)
        self.assertEqual(Solution().visiblePoints([[0, 2], [0, 0]], 90, [1, 1]), 2)
        self.assertEqual(Solution().visiblePoints([[5, 5], [0, 0], [10, 0], [0, 10]], 359, [5, 5]), 4)

    def test_random_against_brute(self):
        r = rng(1610)
        for _ in range(1500):
            span = r.choice((3, 6, 100))
            points = [[r.randint(0, span), r.randint(0, span)] for _ in range(r.randint(1, 15))]
            location = [r.randint(0, span), r.randint(0, span)]
            angle = r.choice((0, 45, 90, 180, 270, 359, r.randint(0, 359)))
            self.assertEqual(
                Solution().visiblePoints(points, angle, location), brute(points, angle, location)
            )

    def test_max_constraints(self):
        r = rng(1)
        points = [[r.randint(0, 100), r.randint(0, 100)] for _ in range(100000)]

        def workload():
            return [Solution().visiblePoints(points, a, [50, 50]) for a in (0, 90, 359)]

        out, seconds = timed(workload)
        self.assertLessEqual(out[0], out[1])
        self.assertLess(seconds, 6.0)


if __name__ == "__main__":
    unittest.main()
