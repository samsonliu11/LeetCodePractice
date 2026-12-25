import unittest

from helpers import load_solution, rng, timed

module = load_solution("1036-escape-a-large-maze.py")
solve = module.Solution().isEscapePossible


def brute(blocked, source, target):
    """Coordinate compression: gaps between interesting lines collapse to one line each."""
    points = [tuple(p) for p in blocked + [source, target]]
    axes = []
    for axis in (0, 1):
        near = {p[axis] + d for p in points for d in (-1, 0, 1)} | {0, 10**6 - 1}
        axes.append({v: i for i, v in enumerate(sorted(v for v in near if 0 <= v < 10**6))})
    walls = {(axes[0][x], axes[1][y]) for x, y in map(tuple, blocked)}
    start = axes[0][source[0]], axes[1][source[1]]
    goal = axes[0][target[0]], axes[1][target[1]]
    seen, stack = {start}, [start]
    while stack:
        x, y = stack.pop()
        for cell in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if (0 <= cell[0] < len(axes[0]) and 0 <= cell[1] < len(axes[1])
                    and cell not in walls and cell not in seen):
                seen.add(cell)
                stack.append(cell)
    return goal in seen


class EscapeALargeMazeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1], [1, 0]], [0, 0], [0, 2]), False)
        self.assertEqual(solve([], [0, 0], [999999, 999999]), True)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            side = random.randint(2, 6)
            base = random.choice((0, 10**6 - side, 500))
            cells = [[base + x, base + y] for x in range(side) for y in range(side)]
            random.shuffle(cells)
            source, target = cells.pop(), cells.pop()
            blocked = cells[:random.randint(0, len(cells))]
            self.assertEqual(solve(blocked, source, target), brute(blocked, source, target))

    def test_large(self):
        corner = [[i, 199 - i] for i in range(200)]
        self.assertFalse(solve(corner, [0, 0], [999999, 999999]))
        self.assertFalse(solve(corner, [999999, 999999], [0, 0]))
        self.assertTrue(solve(corner, [0, 0], [99, 99]))
        result, seconds = timed(solve, corner[1:], [0, 0], [999999, 999999])
        self.assertTrue(result)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
