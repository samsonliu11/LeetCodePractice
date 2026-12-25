import unittest

from helpers import load_solution, rng, timed

module = load_solution("1263-minimum-moves-to-move-a-box-to-their-target-location.py")
solve = module.Solution().minPushBox


def brute(grid):
    """Relax pushes between (box, player component) positions until nothing changes."""
    rows, cols = len(grid), len(grid[0])
    floor = {(r, c) for r in range(rows) for c in range(cols) if grid[r][c] != "#"}
    find = {grid[r][c]: (r, c) for r, c in floor}

    def region(start, box):
        seen, stack = {start}, [start]
        while stack:
            r, c = stack.pop()
            for cell in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                if cell in floor and cell != box and cell not in seen:
                    seen.add(cell)
                    stack.append(cell)
        return frozenset(seen)

    layer, seen, pushes = {(find["B"], region(find["S"], find["B"]))}, set(), 0
    while layer:
        if any(box == find["T"] for box, _ in layer):
            return pushes
        seen |= layer
        following = set()
        for (r, c), area in layer:
            for dr, dc in ((0, 1), (1, 0), (0, -1), (-1, 0)):
                if (r - dr, c - dc) in area and (r + dr, c + dc) in floor:
                    following.add(((r + dr, c + dc), region((r, c), (r + dr, c + dc))))
        layer = following - seen
        pushes += 1
    return -1


class MinimumMovesToMoveABoxToTheirTargetLocationTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(
            solve([['#', '#', '#', '#', '#', '#'], ['#', 'T', '#', '#', '#', '#'], ['#', '.', '.', 'B', '.', '#'], ['#', '.', '#', '#', '.', '#'], ['#', '.', '.', '.', 'S', '#'], ['#', '#', '#', '#', '#', '#']]),
            3,
        )
        self.assertEqual(
            solve([['#', '#', '#', '#', '#', '#'], ['#', 'T', '#', '#', '#', '#'], ['#', '.', '.', 'B', '.', '#'], ['#', '#', '#', '#', '.', '#'], ['#', '.', '.', '.', 'S', '#'], ['#', '#', '#', '#', '#', '#']]),
            -1,
        )
        self.assertEqual(
            solve([['#', '#', '#', '#', '#', '#'], ['#', 'T', '.', '.', '#', '#'], ['#', '.', '#', 'B', '.', '#'], ['#', '.', '.', '.', '.', '#'], ['#', '.', '.', '.', 'S', '#'], ['#', '#', '#', '#', '#', '#']]),
            5,
        )

    def test_random(self):
        random = rng()
        for _ in range(1500):
            rows, cols = random.randint(1, 5), random.randint(3, 5)
            cells = list("SBT") + random.choices(".#", (3, 1), k=rows * cols - 3)
            random.shuffle(cells)
            grid = [cells[r * cols:(r + 1) * cols] for r in range(rows)]
            self.assertEqual(solve(grid), brute(grid), grid)

    def test_large(self):
        grid = [["."] * 20 for _ in range(20)]
        grid[0][0], grid[1][1], grid[19][19] = "S", "B", "T"
        result, seconds = timed(solve, grid)
        self.assertEqual(result, 36)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
