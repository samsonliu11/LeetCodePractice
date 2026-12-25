import unittest

from helpers import load_solution, rng, timed

module = load_solution("1595-minimum-cost-to-connect-two-groups-of-points.py")
solve = module.Solution().connectTwoGroups


def brute(cost):
    rows, cols = len(cost), len(cost[0])
    cells = [(r, c) for r in range(rows) for c in range(cols)]
    best = float("inf")
    for mask in range(1 << len(cells)):
        chosen = [cell for i, cell in enumerate(cells) if mask >> i & 1]
        if len({r for r, _ in chosen}) == rows and len({c for _, c in chosen}) == cols:
            best = min(best, sum(cost[r][c] for r, c in chosen))
    return best


class MinimumCostToConnectTwoGroupsOfPointsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[15, 96], [36, 2]]), 17)
        self.assertEqual(solve([[1, 3, 5], [4, 1, 1], [1, 5, 3]]), 4)
        self.assertEqual(solve([[2, 5, 1], [3, 4, 7], [8, 1, 2], [6, 2, 4], [3, 8, 8]]), 10)

    def test_random(self):
        random = rng()
        for _ in range(60):
            rows = random.randint(1, 4)
            cols = random.randint(1, min(rows, 10 // rows))
            cost = [[random.randint(0, 12) for _ in range(cols)] for _ in range(rows)]
            self.assertEqual(solve(cost), brute(cost), cost)

    def test_large(self):
        result, seconds = timed(solve, [[100] * 12 for _ in range(12)])
        self.assertEqual(result, 1200)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
