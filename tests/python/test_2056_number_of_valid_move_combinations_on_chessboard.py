import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("2056-number-of-valid-move-combinations-on-chessboard.py")
solve = module.Solution().countCombinations


def brute(pieces, positions):
    options = []
    for piece, (r, c) in zip(pieces, positions):
        squares = []
        for y, x in product(range(1, 9), repeat=2):
            straight, diagonal = y == r or x == c, abs(y - r) == abs(x - c)
            if (y, x) == (r, c) or straight and piece != "bishop" or diagonal and piece != "rook":
                squares.append((y, x))
        options.append(squares)
    total = 0
    for goals in product(*options):
        now = [tuple(p) for p in positions]
        valid = True
        while valid and now != list(goals):
            now = [tuple(a + (b > a) - (b < a) for a, b in zip(at, goal))
                   for at, goal in zip(now, goals)]
            valid = len(set(now)) == len(now)
        total += valid
    return total


class NumberOfValidMoveCombinationsOnChessboardTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(['rook'], [[1, 1]]), 15)
        self.assertEqual(solve(['queen'], [[1, 1]]), 22)
        self.assertEqual(solve(['bishop'], [[4, 3]]), 12)

    def test_random(self):
        random = rng()
        for _ in range(12):
            size = random.choice((1, 2, 2, 3))
            pieces = [random.choice(("rook", "bishop")) for _ in range(size)]
            pieces[0] = random.choice(("queen", "rook"))
            spots = random.sample(range(64), size)
            positions = [[s // 8 % 4 + 1, s % 8 + 1] for s in spots]
            if len(set(map(tuple, positions))) == size:
                self.assertEqual(solve(pieces, positions), brute(pieces, positions))

    def test_large(self):
        result, seconds = timed(solve, ["queen", "rook", "rook", "rook"],
                                [[4, 4], [5, 5], [4, 5], [5, 4]])
        self.assertGreater(result, 0)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
