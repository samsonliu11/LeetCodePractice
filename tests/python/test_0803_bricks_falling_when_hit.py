import unittest

from helpers import load_solution, rng, timed

module = load_solution("0803-bricks-falling-when-hit.py")
solve = module.Solution().hitBricks


def brute(grid, hits):
    bricks = {(r, c) for r, row in enumerate(grid) for c, cell in enumerate(row) if cell}

    def stable():
        reached = [brick for brick in bricks if brick[0] == 0]
        seen = set(reached)
        for r, c in reached:
            for other in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                if other in bricks and other not in seen:
                    seen.add(other)
                    reached.append(other)
        return seen
    # Bricks that start unsupported stay in place until a hit makes them count, as the statement implies stability.
    bricks = stable()
    result = []
    for hit in hits:
        bricks.discard(tuple(hit))
        left = stable()
        result.append(len(bricks) - len(left))
        bricks = left
    return result


class BricksFallingWhenHitTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 0, 0, 0], [1, 1, 1, 0]], [[1, 0]]), [2])
        self.assertEqual(solve([[1, 0, 0, 0], [1, 1, 0, 0]], [[1, 1], [1, 0]]), [0, 0])
        self.assertEqual(solve([[0]], [[0, 0]]), [0])

    def test_random(self):
        random = rng()
        for _ in range(2000):
            rows, cols, density = random.randint(1, 5), random.randint(1, 5), random.uniform(0.4, 1)
            grid = [[int(random.random() < density) for _ in range(cols)] for _ in range(rows)]
            cells = [[r, c] for r in range(rows) for c in range(cols)]
            hits = random.sample(cells, random.randint(1, len(cells)))
            original = [row[:] for row in grid]
            self.assertEqual(solve(grid, hits), brute(grid, hits), (grid, hits))
            self.assertEqual(grid, original)

    def test_large(self):
        grid = [[1] * 200 for _ in range(200)]
        hits = [[0, c] for c in range(200)] + [[r, c] for r in range(1, 200) for c in range(200)]
        result, seconds = timed(solve, grid, hits)
        self.assertEqual(result, [0] * 199 + [199 * 200] + [0] * (199 * 200))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
