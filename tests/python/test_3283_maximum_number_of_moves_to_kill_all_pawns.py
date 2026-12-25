import unittest
from collections import deque

from helpers import load_solution, rng, timed

module = load_solution("3283-maximum-number-of-moves-to-kill-all-pawns.py")
solve = module.Solution().maxMoves


class MaximumNumberOfMovesToKillAllPawnsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(1, 1, [[0, 0]]), 4)
        self.assertEqual(solve(0, 2, [[1, 1], [2, 2], [3, 3]]), 8)
        self.assertEqual(solve(0, 0, [[1, 2], [2, 4]]), 3)

    def test_random(self):
        random = rng()

        def moves(a, b):
            seen, queue = {a: 0}, deque([a])
            while b not in seen:
                x, y = queue.popleft()
                for dx, dy in ((1, 2), (2, 1), (2, -1), (1, -2), (-1, -2), (-2, -1), (-2, 1), (-1, 2)):
                    cell = x + dx, y + dy
                    if 0 <= min(cell) and max(cell) < 50 and cell not in seen:
                        seen[cell] = seen[x, y] + 1
                        queue.append(cell)
            return seen[b]

        def play(at, pawns, alice):
            if not pawns:
                return 0
            return (max if alice else min)(steps[at, b] + play(b, pawns - {b}, not alice) for b in pawns)

        for _ in range(40):
            span = random.choice((3, 6, 50))
            base = random.choice((0, 50 - span))
            cells = random.sample([(base + x, base + y) for x in range(span) for y in range(span)], random.randint(2, 6))
            steps = {(a, b): moves(a, b) for a in cells for b in cells}
            expected = play(cells[0], frozenset(cells[1:]), True)
            self.assertEqual(solve(*cells[0], [list(c) for c in cells[1:]]), expected)

    def test_large(self):
        _, seconds = timed(solve, 0, 0, [[49 - i, 3 * i] for i in range(15)])
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
