import unittest
from collections import deque
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("0864-shortest-path-to-get-all-keys.py")
solve = module.Solution().shortestPathAllKeys


def brute(grid):
    """Tries every pickup order, walking directly to each next key with the locks opened so far."""
    where = {c: (r, i) for r, row in enumerate(grid) for i, c in enumerate(row) if c.isalpha() or c == "@"}

    def walk(source, target, held):
        distance, pending = {source: 0}, deque([source])
        while pending:
            r, c = cell = pending.popleft()
            for y, x in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                if not (0 <= y < len(grid) and 0 <= x < len(grid[0])) or (y, x) in distance:
                    continue
                kind = grid[y][x]
                if kind == "#" or kind.isupper() and kind.lower() not in held:
                    continue
                distance[y, x] = distance[cell] + 1
                pending.append((y, x))
        return distance.get(target)

    best = None
    for order in permutations([c for c in where if c.islower()]):
        total, at = 0, "@"
        for i, key in enumerate(order):
            part = walk(where[at], where[key], order[:i])
            if part is None:
                break
            total, at = total + part, key
        else:
            best = total if best is None else min(best, total)
    return -1 if best is None else best


class ShortestPathToGetAllKeysTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(["@.a..", "###.#", "b.A.B"]), 8)
        self.assertEqual(solve(["@..aA", "..B#.", "....b"]), 6)
        self.assertEqual(solve(["@Aa"]), -1)

    def test_random(self):
        random = rng()
        for _ in range(1200):
            rows, cols, keys = random.randint(2, 5), random.randint(4, 6), random.randint(1, 3)
            cells = list("@" + "abc"[:keys] + "ABC"[:keys])
            cells += random.choices(".#", weights=(3, 1), k=rows * cols - len(cells))
            random.shuffle(cells)
            grid = ["".join(cells[r * cols:(r + 1) * cols]) for r in range(rows)]
            self.assertEqual(solve(grid), brute(grid), grid)

    def test_large(self):
        grid = [["."] * 30 for _ in range(30)]
        grid[0][0] = "@"
        for i, (r, c) in enumerate(((0, 29), (29, 0), (29, 29), (15, 15), (0, 15), (15, 0))):
            grid[r][c] = "abcdef"[i]
            grid[r][c - 1 if c else 1] = "ABCDEF"[(i + 1) % 6]
        result, seconds = timed(solve, ["".join(row) for row in grid])
        self.assertGreater(result, 80)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
