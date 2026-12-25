import unittest

from helpers import load_solution, rng, timed

module = load_solution("1499-max-value-of-equation.py")
solve = module.Solution().findMaxValueOfEquation


def brute(points, k):
    return max(a[1] + b[1] + b[0] - a[0] for i, a in enumerate(points)
               for b in points[i + 1:] if b[0] - a[0] <= k)


class MaxValueOfEquationTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 3], [2, 0], [5, 10], [6, -10]], 1), 4)
        self.assertEqual(solve([[0, 0], [3, 0], [9, 2]], 3), 3)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            xs = sorted(random.sample(range(-15, 15), random.randint(2, 10)))
            points = [[x, random.randint(-9, 9)] for x in xs]
            k = random.randint(min(b - a for a, b in zip(xs, xs[1:])), 30)
            self.assertEqual(solve(points, k), brute(points, k))

    def test_large(self):
        points = [[i, 10**8 - i] for i in range(10**5)]
        result, seconds = timed(solve, points, 2 * 10**8)
        self.assertEqual(result, 2 * 10**8)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
