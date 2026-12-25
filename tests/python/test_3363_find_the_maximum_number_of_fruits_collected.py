import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("3363-find-the-maximum-number-of-fruits-collected.py")
solve = module.Solution().maxCollectedFruits


class FindTheMaximumNumberOfFruitsCollectedTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2, 3, 4], [5, 6, 8, 7], [9, 10, 11, 12], [13, 14, 15, 16]]), 100)
        self.assertEqual(solve([[1, 1], [1, 1]]), 4)

    def test_random(self):
        random = rng()

        def walks(n, r, c, moves):
            found = set()
            for steps in product(moves, repeat=n - 1):
                i, j, cells = r, c, {(r, c)}
                for di, dj in steps:
                    i, j = i + di, j + dj
                    if not (0 <= i < n and 0 <= j < n):
                        break
                    cells.add((i, j))
                else:
                    if (i, j) == (n - 1, n - 1):
                        found.add(frozenset(cells))
            return found

        for n in (2, 3, 4):
            routes = [walks(n, 0, 0, ((1, 1), (1, 0), (0, 1))), walks(n, 0, n - 1, ((1, -1), (1, 0), (1, 1))),
                      walks(n, n - 1, 0, ((-1, 1), (0, 1), (1, 1)))]
            unions = {a | b | c for a, b, c in product(*routes)}
            for _ in range(60):
                fruits = [[random.randint(0, 9) for _ in range(n)] for _ in range(n)]
                self.assertEqual(solve(fruits), max(sum(fruits[i][j] for i, j in cells) for cells in unions))

    def test_large(self):
        result, seconds = timed(solve, [[1] * 1000 for _ in range(1000)])
        self.assertEqual(result, 1000 + 2 * 999)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
