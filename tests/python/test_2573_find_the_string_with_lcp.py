import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("2573-find-the-string-with-lcp.py")
solve = module.Solution().findTheString


def matrix(word):
    n = len(word)

    def common(i, j):
        length = 0
        while max(i, j) + length < n and word[i + length] == word[j + length]:
            length += 1
        return length

    return [[common(i, j) for j in range(n)] for i in range(n)]


class FindTheStringWithLcpTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[4, 0, 2, 0], [0, 3, 0, 1], [2, 0, 2, 0], [0, 1, 0, 1]]), 'abab')
        self.assertEqual(solve([[4, 3, 2, 1], [3, 3, 2, 1], [2, 2, 2, 1], [1, 1, 1, 1]]), 'aaaa')
        self.assertEqual(solve([[4, 3, 2, 1], [3, 3, 2, 1], [2, 2, 2, 1], [1, 1, 1, 3]]), '')

    def test_random(self):
        random = rng()
        for n in range(1, 6):
            smallest = {}
            for word in product("abcde"[:n], repeat=n):
                smallest.setdefault(str(matrix(word)), "".join(word))
            for word in smallest.values():
                grid = matrix(word)
                self.assertEqual(solve(grid), word)
                grid[random.randrange(n)][random.randrange(n)] = random.randint(0, n)
                self.assertEqual(solve(grid), smallest.get(str(grid), ""))

    def test_large(self):
        n = 1000
        grid = [[n - max(i, j) for j in range(n)] for i in range(n)]
        result, seconds = timed(solve, grid)
        self.assertEqual(result, "a" * n)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
