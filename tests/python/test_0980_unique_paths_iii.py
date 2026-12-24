import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("0980-unique-paths-iii.py")
solve = module.Solution().uniquePathsIII


def brute(grid):
    cells = {(r, c): value for r, row in enumerate(grid) for c, value in enumerate(row) if value != -1}
    start, = (cell for cell, value in cells.items() if value == 1)
    end, = (cell for cell, value in cells.items() if value == 2)
    empty = [cell for cell, value in cells.items() if value == 0]
    return sum(all(abs(a[0] - b[0]) + abs(a[1] - b[1]) == 1 for a, b in zip((start, *order), (*order, end)))
               for order in permutations(empty))


class UniquePathsIiiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 0, 0, 0], [0, 0, 0, 0], [0, 0, 2, -1]]), 2)
        self.assertEqual(solve([[1, 0, 0, 0], [0, 0, 0, 0], [0, 0, 0, 2]]), 4)
        self.assertEqual(solve([[0, 1], [2, 0]]), 0)
        self.assertEqual(solve([[1, 2]]), 1)

    def test_random(self):
        random = rng()
        for _ in range(400):
            rows, cols = random.choice(((1, 4), (2, 3), (3, 3), (2, 4), (3, 2)))
            walkable = random.randint(0, min(6, rows * cols - 2))
            values = [1, 2] + [0] * walkable + [-1] * (rows * cols - 2 - walkable)
            random.shuffle(values)
            grid = [values[r * cols:(r + 1) * cols] for r in range(rows)]
            self.assertEqual(solve(grid), brute(grid), grid)

    def test_large(self):
        for rows, cols in ((4, 5), (2, 10), (1, 20)):
            grid = [[0] * cols for _ in range(rows)]
            grid[0][0], grid[-1][-1] = 1, 2
            self.assertLess(timed(solve, grid)[1], 1)


if __name__ == "__main__":
    unittest.main()
