import unittest

from helpers import load_solution, rng, timed

module = load_solution("0407-trapping-rain-water-ii.py")
solve = module.Solution().trapRainWater


def brute(heights):
    """Lowers a flooded surface until every interior cell is held by its neighbors."""
    rows, cols = len(heights), len(heights[0])
    level = [[h if r in (0, rows - 1) or c in (0, cols - 1) else 10**6 for c, h in enumerate(row)]
             for r, row in enumerate(heights)]
    changed = True
    while changed:
        changed = False
        for r in range(1, rows - 1):
            for c in range(1, cols - 1):
                held = max(heights[r][c], min(level[r - 1][c], level[r + 1][c], level[r][c - 1], level[r][c + 1]))
                if held < level[r][c]:
                    level[r][c], changed = held, True
    return sum(map(sum, level)) - sum(map(sum, heights))


class TrappingRainWaterIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 4, 3, 1, 3, 2], [3, 2, 1, 3, 2, 4], [2, 3, 3, 2, 3, 1]]), 4)
        self.assertEqual(solve([[3, 3, 3, 3, 3], [3, 2, 2, 2, 3], [3, 2, 1, 2, 3], [3, 2, 2, 2, 3], [3, 3, 3, 3, 3]]), 10)
        self.assertEqual(solve([[5]]), 0)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            rows, cols, limit = random.randint(1, 7), random.randint(1, 7), random.choice((3, 20000))
            heights = [[random.randint(0, limit) for _ in range(cols)] for _ in range(rows)]
            self.assertEqual(solve(heights), brute(heights), heights)

    def test_large(self):
        bowl = [[20000 if r in (0, 199) or c in (0, 199) else 0 for c in range(200)] for r in range(200)]
        result, seconds = timed(solve, bowl)
        self.assertEqual(result, 198 * 198 * 20000)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
