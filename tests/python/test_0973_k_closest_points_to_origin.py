import unittest

from helpers import load_solution, rng, timed

module = load_solution("0973-k-closest-points-to-origin.py")
solve = module.Solution().kClosest


def distances(points):
    return sorted(x * x + y * y for x, y in points)


class KClosestPointsToOriginTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 3], [-2, 2]], 1), [[-2, 2]])
        self.assertCountEqual(solve([[3, 3], [5, -1], [-2, 4]], 2), [[3, 3], [-2, 4]])

    def test_random(self):
        random = rng()
        for _ in range(2000):
            points = [[random.randint(-4, 4), random.randint(-4, 4)] for _ in range(random.randint(1, 12))]
            k = random.randint(1, len(points))
            result = solve(points, k)
            self.assertEqual(distances(result), distances(points)[:k])
            remaining = points[:]
            for point in result:
                remaining.remove(point)

    def test_large(self):
        points = [[10000 - i, i - 10000] for i in range(10000)]
        for k in (1, 5000, 10000):
            result, seconds = timed(solve, points, k)
            self.assertEqual(distances(result), distances(points)[:k])
            self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
