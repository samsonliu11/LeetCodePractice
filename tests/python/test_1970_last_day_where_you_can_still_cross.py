import unittest

from helpers import load_solution, rng, timed

module = load_solution("1970-last-day-where-you-can-still-cross.py")
solve = module.Solution().latestDayToCross


def brute(row, col, cells):
    for day in range(len(cells), -1, -1):
        water = {tuple(cell) for cell in cells[:day]}
        reached = [(1, c) for c in range(1, col + 1) if (1, c) not in water]
        seen = set(reached)
        for r, c in reached:
            if r == row:
                return day
            for y, x in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                if 1 <= y <= row and 1 <= x <= col and (y, x) not in water and (y, x) not in seen:
                    seen.add((y, x))
                    reached.append((y, x))


class LastDayWhereYouCanStillCrossTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2, 2, [[1, 1], [2, 1], [1, 2], [2, 2]]), 2)
        self.assertEqual(solve(2, 2, [[1, 1], [1, 2], [2, 1], [2, 2]]), 1)
        self.assertEqual(solve(3, 3, [[1, 2], [2, 1], [3, 3], [2, 2], [1, 1], [1, 3], [2, 3], [3, 2], [3, 1]]), 3)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            row, col = random.randint(2, 5), random.randint(2, 5)
            cells = [[r, c] for r in range(1, row + 1) for c in range(1, col + 1)]
            random.shuffle(cells)
            self.assertEqual(solve(row, col, cells), brute(row, col, cells), cells)

    def test_large(self):
        random = rng()
        for row, col in ((141, 141), (2, 10000), (10000, 2)):
            cells = [[r, c] for r in range(1, row + 1) for c in range(1, col + 1)]
            random.shuffle(cells)
            self.assertLess(timed(solve, row, col, cells)[1], 2)


if __name__ == "__main__":
    unittest.main()
