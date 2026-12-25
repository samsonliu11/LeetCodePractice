import unittest

from helpers import load_solution, rng, timed

module = load_solution("4046-minimum-cost-path-with-at-most-k-turns.py")
solve = module.Solution().minCost


def brute(grid, k):
    m, n = len(grid), len(grid[0])
    moves = [(0, 1), (1, 0), (0, -1), (-1, 0)]
    best = {(0, 0, d, 0): grid[0][0] for d in range(4)}
    stack = list(best)
    while stack:
        state = stack.pop()
        r, c, d, turns = state
        for e, (dr, dc) in enumerate(moves):
            y, x, used = r + dr, c + dc, turns + (e != d)
            if 0 <= y < m and 0 <= x < n and used <= k:
                cost = best[state] + grid[y][x]
                if cost < best.get((y, x, e, used), 10**9):
                    best[y, x, e, used] = cost
                    stack.append((y, x, e, used))
    return min((v for (r, c, _, _), v in best.items() if (r, c) == (m - 1, n - 1)), default=-1)


class MinimumCostPathWithAtMostKTurnsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[2, 7, 3], [1, 4, 5]], 1), 12)
        self.assertEqual(solve([[4, 1, 9], [3, 2, 5], [4, 8, 6]], 2), 20)
        self.assertEqual(solve([[1, 9], [3, 4]], 0), -1)

    def test_random(self):
        random = rng()
        for _ in range(400):
            m, n = random.randint(1, 4), random.randint(1, 4)
            grid = [[random.choice((0, 1, 2, 30)) for _ in range(n)] for _ in range(m)]
            k = random.randrange(min(m, n))
            self.assertEqual(solve(grid, k), brute(grid, k), (grid, k))

    def test_detour(self):
        grid = [[1, 1, 1, 1, 1], [99, 99, 99, 99, 1], [1, 1, 1, 1, 1], [1, 99, 99, 99, 99], [1, 1, 1, 1, 1]]
        self.assertEqual(solve(grid, 4), 17)

    def test_large(self):
        result, seconds = timed(solve, [[1] * 75 for _ in range(75)], 74)
        self.assertEqual(result, 149)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
