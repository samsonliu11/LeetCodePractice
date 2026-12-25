import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("1568-minimum-number-of-days-to-disconnect-island.py")
solve = module.Solution().minDays


def brute(grid):
    land = {(r, c) for r, row in enumerate(grid) for c, cell in enumerate(row) if cell}

    def islands(cells):
        left, count = set(cells), 0
        while left:
            stack, count = [left.pop()], count + 1
            while stack:
                r, c = stack.pop()
                for cell in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                    if cell in left:
                        left.remove(cell)
                        stack.append(cell)
        return count

    for days in range(3):
        if any(islands(land - set(gone)) != 1 for gone in combinations(land, days)):
            return days


class MinimumNumberOfDaysToDisconnectIslandTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1, 1, 0], [0, 1, 1, 0], [0, 0, 0, 0]]), 2)
        self.assertEqual(solve([[1, 1]]), 2)

    def test_random(self):
        random = rng()
        seen = set()
        for _ in range(1500):
            rows, cols, density = random.randint(1, 4), random.randint(1, 5), random.uniform(0.4, 1)
            grid = [[int(random.random() < density) for _ in range(cols)] for _ in range(rows)]
            expected = brute(grid)
            seen.add(expected)
            self.assertEqual(solve(grid), expected, grid)
        self.assertEqual(seen, {0, 1, 2})

    def test_large(self):
        snake = [[1] * 30 if r % 2 == 0 else [0] * 30 for r in range(30)]
        for r in range(1, 30, 2):
            snake[r][29 if r % 4 == 1 else 0] = 1
        result, seconds = timed(solve, snake)
        self.assertEqual(result, 1)
        self.assertEqual(solve([[1] * 30 for _ in range(30)]), 2)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
