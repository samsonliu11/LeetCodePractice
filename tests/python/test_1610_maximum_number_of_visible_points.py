import unittest
from math import atan2, degrees

from helpers import load_solution, rng

module = load_solution("1610-maximum-number-of-visible-points.py")
solve = module.Solution().visiblePoints


class MaximumNumberOfVisiblePointsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[2, 1], [2, 2], [3, 3]], 90, [1, 1]), 3)
        self.assertEqual(solve([[2, 1], [2, 2], [3, 4], [1, 1]], 90, [1, 1]), 4)
        self.assertEqual(solve([[1, 0], [2, 1]], 13, [1, 1]), 1)

    def test_random(self):
        random = rng()
        for _ in range(500):
            points = [[random.randint(0, 6), random.randint(0, 6)] for _ in range(random.randint(1, 12))]
            px, py = random.randint(0, 6), random.randint(0, 6)
            angle = random.choice((0, 13, 45, 90, 180, 270, 359))
            away = [degrees(atan2(y - py, x - px)) for x, y in points if [x, y] != [px, py]]
            most = max((sum((b - a + 1e-7) % 360 <= angle + 2e-7 for b in away) for a in away), default=0)
            self.assertEqual(solve(points, angle, [px, py]), most + len(points) - len(away))


if __name__ == "__main__":
    unittest.main()
