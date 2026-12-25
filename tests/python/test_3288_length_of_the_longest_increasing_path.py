import unittest

from helpers import load_solution, rng

module = load_solution("3288-length-of-the-longest-increasing-path.py")
solve = module.Solution().maxPathLength


class LengthOfTheLongestIncreasingPathTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[3, 1], [2, 2], [4, 1], [0, 0], [5, 3]], 1), 3)
        self.assertEqual(solve([[2, 1], [7, 0], [5, 6]], 2), 2)

    def test_random(self):
        random = rng()
        for _ in range(400):
            points = random.sample([[x, y] for x in range(6) for y in range(6)], random.randint(1, 14))
            k = random.randrange(len(points))

            def chain(point, sign):
                return max((1 + chain(q, sign) for q in points if (q[0] - point[0]) * sign > 0 < (q[1] - point[1]) * sign),
                           default=0)

            self.assertEqual(solve(points, k), 1 + chain(points[k], 1) + chain(points[k], -1))


if __name__ == "__main__":
    unittest.main()
