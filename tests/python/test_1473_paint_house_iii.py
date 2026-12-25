import unittest
from itertools import groupby, product

from helpers import load_solution, rng, timed

module = load_solution("1473-paint-house-iii.py")
solve = module.Solution().minCost


class PaintHouseIiiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([0, 0, 0, 0, 0], [[1, 10], [10, 1], [10, 1], [1, 10], [5, 1]], 5, 2, 3), 9)
        self.assertEqual(solve([0, 2, 1, 2, 0], [[1, 10], [10, 1], [10, 1], [1, 10], [5, 1]], 5, 2, 3), 11)
        self.assertEqual(solve([3, 1, 2, 3], [[1, 1, 1], [1, 1, 1], [1, 1, 1], [1, 1, 1]], 4, 3, 3), -1)

    def test_random(self):
        random = rng()
        for _ in range(300):
            m, n = random.randint(1, 5), random.randint(1, 3)
            houses = [random.choice([0, 0, random.randint(1, n)]) for _ in range(m)]
            cost = [[random.randint(1, 9) for _ in range(n)] for _ in range(m)]
            target = random.randint(1, m)
            best = min((sum(cost[i][c - 1] for i, c in enumerate(paint) if not houses[i])
                        for paint in product(range(1, n + 1), repeat=m)
                        if all(h in (0, c) for h, c in zip(houses, paint)) and len(list(groupby(paint))) == target), default=-1)
            self.assertEqual(solve(houses, cost, m, n, target), best)

    def test_large(self):
        _, seconds = timed(solve, [0] * 100, [[1 + (i * j) % 97 for j in range(20)] for i in range(100)], 100, 20, 100)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
