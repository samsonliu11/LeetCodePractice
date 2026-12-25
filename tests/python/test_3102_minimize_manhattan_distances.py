import unittest

from helpers import load_solution, rng

module = load_solution("3102-minimize-manhattan-distances.py")
solve = module.Solution().minimumDistance


class MinimizeManhattanDistancesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[3, 10], [5, 15], [10, 2], [4, 4]]), 12)
        self.assertEqual(solve([[1, 1], [1, 1], [1, 1]]), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            points = [[random.randint(1, 12), random.randint(1, 12)] for _ in range(random.randint(3, 9))]
            expected = min(max(abs(a - c) + abs(b - d) for a, b in rest for c, d in rest)
                           for rest in (points[:i] + points[i + 1:] for i in range(len(points))))
            self.assertEqual(solve(points), expected)


if __name__ == "__main__":
    unittest.main()
