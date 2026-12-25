import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("3625-count-number-of-trapezoids-ii.py")
solve = module.Solution().countTrapezoids


class CountNumberOfTrapezoidsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[-3, 2], [3, 0], [2, 3], [3, 2], [2, -3]]), 2)
        self.assertEqual(solve([[0, 0], [1, 0], [0, 1], [2, 1]]), 1)

    def test_random(self):
        random = rng()

        def cross(o, a, b):
            return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0])

        def trapezoid(quad):
            a, b, c, d = quad
            for p, q, r, s in ((a, b, c, d), (a, b, d, c), (a, c, b, d)):
                turns = {(t > 0) - (t < 0) for t in (cross(p, q, r), cross(q, r, s), cross(r, s, p), cross(s, p, q))}
                if turns in ({1}, {-1}):
                    sides = [(v[0] - u[0], v[1] - u[1]) for u, v in ((p, q), (q, r), (r, s), (s, p))]
                    return any(e[0] * f[1] == e[1] * f[0] for e, f in ((sides[0], sides[2]), (sides[1], sides[3])))
            return False

        for _ in range(150):
            points = random.sample([[x, y] for x in range(-2, 4) for y in range(-2, 3)], random.randint(4, 9))
            self.assertEqual(solve(points), sum(map(trapezoid, combinations(points, 4))))

    def test_large(self):
        random = rng()
        points = random.sample([[x, y] for x in range(-20, 21) for y in range(-20, 21)], 500)
        _, seconds = timed(solve, points)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
