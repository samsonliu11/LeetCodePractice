import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

Solution = load_solution("0593-valid-square.py").Solution


def brute(*pts):
    for a, b, c, d in permutations(pts):
        sides = [(b[0] - a[0], b[1] - a[1]), (c[0] - b[0], c[1] - b[1]),
                 (d[0] - c[0], d[1] - c[1]), (a[0] - d[0], a[1] - d[1])]
        lens = {x * x + y * y for x, y in sides}
        right = all(
            sides[i][0] * sides[(i + 1) % 4][0] + sides[i][1] * sides[(i + 1) % 4][1] == 0
            for i in range(4)
        )
        if len(lens) == 1 and 0 not in lens and right:
            return True
    return False


class TestValidSquare(unittest.TestCase):
    def test_examples(self):
        self.assertTrue(Solution().validSquare([0, 0], [1, 1], [1, 0], [0, 1]))
        self.assertFalse(Solution().validSquare([0, 0], [1, 1], [1, 0], [0, 12]))
        self.assertTrue(Solution().validSquare([1, 0], [-1, 0], [0, 1], [0, -1]))

    def test_edge_cases(self):
        self.assertFalse(Solution().validSquare([0, 0], [0, 0], [0, 0], [0, 0]))
        self.assertFalse(Solution().validSquare([0, 0], [1, 1], [0, 0], [1, 1]))
        self.assertFalse(Solution().validSquare([0, 0], [2, 1], [3, 3], [1, 2]))
        self.assertFalse(Solution().validSquare([0, 0], [2, 0], [2, 1], [0, 1]))
        self.assertTrue(Solution().validSquare([-10**4, -10**4], [10**4, 10**4], [-10**4, 10**4], [10**4, -10**4]))
        self.assertTrue(Solution().validSquare([0, 0], [3, 1], [2, 4], [-1, 3]))

    def test_random_against_brute(self):
        r = rng(593)
        for i in range(4000):
            if i % 2:
                x, y, dx, dy = (r.randint(-4, 4) for _ in range(4))
                pts = [[x, y], [x + dx, y + dy], [x + dx - dy, y + dy + dx], [x - dy, y + dx]]
                k = r.randrange(4)
                pts[k] = [pts[k][0] + r.randint(-1, 1), pts[k][1] + r.randint(-1, 1)]
                r.shuffle(pts)
            else:
                pts = [[r.randint(-2, 2), r.randint(-2, 2)] for _ in range(4)]
            self.assertEqual(Solution().validSquare(*pts), brute(*pts))

    def test_max_constraints(self):
        pts = ([-10**4, -10**4], [10**4, -10**4], [10**4, 10**4], [-10**4, 10**4])

        def workload():
            return all(Solution().validSquare(*pts) for _ in range(100000))

        ok, seconds = timed(workload)
        self.assertTrue(ok)
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
