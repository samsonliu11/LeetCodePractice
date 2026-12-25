import unittest

from helpers import load_solution

module = load_solution("1284-minimum-number-of-flips-to-convert-binary-matrix-to-zero-matrix.py")
solve = module.Solution().minFlips


def flipped(grid, r, c):
    return tuple(tuple(v ^ (abs(y - r) + abs(x - c) <= 1) for x, v in enumerate(row))
                 for y, row in enumerate(grid))


def distances(rows, cols):
    """Flips are involutions: search once from the zero matrix."""
    layer, found, steps = {((0,) * cols,) * rows}, {}, 0
    while layer:
        found.update(dict.fromkeys(layer, steps))
        layer = {flipped(grid, r, c) for grid in layer
                 for r in range(rows) for c in range(cols)} - found.keys()
        steps += 1
    return found


class MinimumNumberOfFlipsToConvertBinaryMatrixToZeroMatrixTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 0], [0, 1]]), 3)
        self.assertEqual(solve([[0]]), 0)
        self.assertEqual(solve([[1, 0, 0], [1, 0, 0]]), -1)

    def test_all(self):
        for rows in range(1, 4):
            for cols in range(1, 4):
                known = distances(rows, cols)
                for code in range(1 << rows * cols):
                    grid = tuple(tuple(code >> r * cols + c & 1 for c in range(cols))
                                 for r in range(rows))
                    if rows * cols < 9 or code % 7 == 0:
                        self.assertEqual(solve(list(map(list, grid))), known.get(grid, -1))


if __name__ == "__main__":
    unittest.main()
