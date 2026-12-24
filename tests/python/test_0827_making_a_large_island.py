import unittest

from helpers import load_solution, rng, timed

module = load_solution("0827-making-a-large-island.py")
solve = module.Solution().largestIsland


def brute(grid):
    n = len(grid)
    land = {(r, c) for r in range(n) for c in range(n) if grid[r][c]}

    def largest(cells):
        best, left = 0, set(cells)
        while left:
            island = [left.pop()]
            for r, c in island:
                for other in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                    if other in left:
                        left.remove(other)
                        island.append(other)
            best = max(best, len(island))
        return best
    return max(largest(land | {(r, c)}) for r in range(n) for c in range(n))


class MakingALargeIslandTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 0], [0, 1]]), 3)
        self.assertEqual(solve([[1, 1], [1, 0]]), 4)
        self.assertEqual(solve([[1, 1], [1, 1]]), 4)
        self.assertEqual(solve([[0]]), 1)

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n, density = random.randint(1, 5), random.random()
            grid = [[int(random.random() < density) for _ in range(n)] for _ in range(n)]
            original = [row[:] for row in grid]
            self.assertEqual(solve(grid), brute(grid), grid)
            self.assertEqual(grid, original)

    def test_large(self):
        full = [[1] * 500 for _ in range(500)]
        full[250][250] = 0
        checker = [[(r + c) % 2 for c in range(500)] for r in range(500)]
        for grid, expected in ((full, 250000), (checker, 5)):
            result, seconds = timed(solve, grid)
            self.assertEqual(result, expected)
            self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
