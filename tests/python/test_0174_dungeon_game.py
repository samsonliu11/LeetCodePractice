import unittest

from helpers import load_solution, rng, timed

module = load_solution("0174-dungeon-game.py")
solve = module.Solution().calculateMinimumHP


def brute(dungeon):
    rows, cols = len(dungeon), len(dungeon[0])

    def lowest(r, c, total, low):
        """Yields the minimum running total along every path."""
        total += dungeon[r][c]
        low = min(low, total)
        if (r, c) == (rows - 1, cols - 1):
            yield low
        if r + 1 < rows:
            yield from lowest(r + 1, c, total, low)
        if c + 1 < cols:
            yield from lowest(r, c + 1, total, low)
    return 1 - max(lowest(0, 0, 0, 0))


class DungeonGameTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[-2, -3, 3], [-5, -10, 1], [10, 30, -5]]), 7)
        self.assertEqual(solve([[0]]), 1)
        self.assertEqual(solve([[100]]), 1)
        self.assertEqual(solve([[-1000]]), 1001)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            rows, cols, limit = random.randint(1, 5), random.randint(1, 5), random.choice((3, 1000))
            dungeon = [[random.randint(-limit, limit) for _ in range(cols)] for _ in range(rows)]
            self.assertEqual(solve(dungeon), brute(dungeon), dungeon)

    def test_large(self):
        result, seconds = timed(solve, [[-1000] * 200 for _ in range(200)])
        self.assertEqual(result, 399001)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
