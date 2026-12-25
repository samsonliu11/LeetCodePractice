import unittest
from itertools import combinations

from helpers import load_solution

module = load_solution("0782-transform-to-chessboard.py")
solve = module.Solution().movesToChessboard


def neighbors(board):
    for a, b in combinations(range(len(board)), 2):
        rows = list(board)
        rows[a], rows[b] = rows[b], rows[a]
        yield tuple(rows)
        yield tuple(tuple(row[{a: b, b: a}.get(i, i)] for i in range(len(row))) for row in board)


def all_distances(n):
    """Moves are reversible, so one search from both chessboards settles every board."""
    layer = {tuple(tuple((r + c + s) % 2 for c in range(n)) for r in range(n)) for s in (0, 1)}
    distances, steps = {}, 0
    while layer:
        distances.update(dict.fromkeys(layer, steps))
        layer = {to for board in layer for to in neighbors(board)} - distances.keys()
        steps += 1
    return distances


class TransformToChessboardTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1, 1, 0], [0, 1, 1, 0], [1, 0, 0, 1], [1, 0, 0, 1]]), 2)
        self.assertEqual(solve([[0, 1], [1, 0]]), 0)
        self.assertEqual(solve([[1, 0], [1, 0]]), -1)

    def test_all_small(self):
        for n in (2, 3, 4):
            distances = all_distances(n)
            for code in range(1 << n * n):
                board = tuple(tuple(code >> n * r + c & 1 for c in range(n)) for r in range(n))
                if n < 4 or board in distances or code % 97 == 0:
                    self.assertEqual(solve(list(map(list, board))), distances.get(board, -1), board)

    def test_five(self):
        for board, moves in all_distances(5).items():
            self.assertEqual(solve(list(map(list, board))), moves)

    def test_large(self):
        order = [i for i in range(30) if i % 2] + [i for i in range(30) if i % 2 == 0]
        self.assertEqual(solve([[(r + c) % 2 for c in order] for r in order]), 14)


if __name__ == "__main__":
    unittest.main()
