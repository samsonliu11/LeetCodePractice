import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("1591-strange-printer-ii.py")
solve = module.Solution().isPrintable


def brute(grid):
    rows, cols = len(grid), len(grid[0])
    cells = {}
    for r in range(rows):
        for c in range(cols):
            cells.setdefault(grid[r][c], []).append((r, c))
    for order in permutations(cells):
        canvas = [[0] * cols for _ in range(rows)]
        for color in order:
            ys, xs = zip(*cells[color])
            for r in range(min(ys), max(ys) + 1):
                for c in range(min(xs), max(xs) + 1):
                    canvas[r][c] = color
        if canvas == grid:
            return True
    return False


class StrangePrinterIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 1, 1, 1], [1, 2, 2, 1], [1, 2, 2, 1], [1, 1, 1, 1]]), True)
        self.assertEqual(solve([[1, 1, 1, 1], [1, 1, 3, 3], [1, 1, 3, 4], [5, 5, 1, 4]]), True)
        self.assertEqual(solve([[1, 2, 1], [2, 1, 2], [1, 2, 1]]), False)

    def test_random(self):
        random = rng()
        outcomes = []
        for _ in range(1200):
            rows, cols = random.randint(1, 4), random.randint(1, 4)
            grid = [[1] * cols for _ in range(rows)]
            for color in range(2, random.randint(2, 6)):
                top, left = random.randrange(rows), random.randrange(cols)
                for r in range(top, random.randint(top, rows - 1) + 1):
                    for c in range(left, random.randint(left, cols - 1) + 1):
                        grid[r][c] = color
            if random.random() < 0.5:
                grid[random.randrange(rows)][random.randrange(cols)] = random.randint(1, 5)
            outcomes.append(brute(grid))
            self.assertEqual(solve(grid), outcomes[-1], grid)
        self.assertEqual(set(outcomes), {True, False})

    def test_large(self):
        nested = [[min(r, c, 59 - r, 59 - c) + 1 for c in range(60)] for r in range(60)]
        self.assertTrue(solve(nested))
        striped = [[(r + c) % 60 + 1 for c in range(60)] for r in range(60)]
        result, seconds = timed(solve, striped)
        self.assertFalse(result)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
