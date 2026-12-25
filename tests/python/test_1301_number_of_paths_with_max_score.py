import unittest
from collections import Counter
from math import comb

from helpers import load_solution, rng, timed

module = load_solution("1301-number-of-paths-with-max-score.py")
solve = module.Solution().pathsWithMaxScore


def brute(board):
    n, scores = len(board), Counter()

    def walk(r, c, total):
        if r < 0 or c < 0 or board[r][c] == "X":
            return
        if r == c == 0:
            scores[total] += 1
            return
        total += int(board[r][c]) if board[r][c].isdigit() else 0
        for up, left in ((1, 0), (0, 1), (1, 1)):
            walk(r - up, c - left, total)

    walk(n - 1, n - 1, 0)
    return list(max(scores.items())) if scores else [0, 0]


def make_board(n, pick):
    cells = [pick() for _ in range(n * n)]
    cells[0], cells[-1] = "E", "S"
    return ["".join(cells[i:i + n]) for i in range(0, n * n, n)]


class NumberOfPathsWithMaxScoreTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(["E23", "2X2", "12S"]), [7, 1])
        self.assertEqual(solve(["E12", "1X1", "21S"]), [4, 2])
        self.assertEqual(solve(["E11", "XXX", "11S"]), [0, 0])

    def test_random(self):
        random = rng()
        for _ in range(1000):
            letters = random.choice(("12", "123X", "19XX"))
            board = make_board(random.randint(2, 5), lambda: random.choice(letters))
            self.assertEqual(solve(board), brute(board), board)

    def test_large(self):
        result, seconds = timed(solve, make_board(100, lambda: "9"))
        self.assertEqual(result, [9 * 197, comb(198, 99) % (10**9 + 7)])
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
