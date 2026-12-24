import unittest
from itertools import product

from helpers import load_solution, timed

module = load_solution("1220-count-vowels-permutation.py")
solve = module.Solution().countVowelPermutation

FOLLOWS = {"a": "e", "e": "ai", "i": "aeou", "o": "iu", "u": "a"}


def brute(n):
    return sum(all(y in FOLLOWS[x] for x, y in zip(word, word[1:])) for word in product("aeiou", repeat=n))


def matrix_count(n):
    """Exact count through repeated squaring of the transition matrix."""
    mod = 10**9 + 7

    def multiply(p, q):
        return [[sum(x * y for x, y in zip(row, col)) % mod for col in zip(*q)] for row in p]
    result = [[int(i == j) for j in range(5)] for i in range(5)]
    base = [[int(y in FOLLOWS[x]) for y in "aeiou"] for x in "aeiou"]
    power = n - 1
    while power:
        if power & 1:
            result = multiply(result, base)
        base = multiply(base, base)
        power >>= 1
    return sum(map(sum, result)) % mod


class CountVowelsPermutationTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual([solve(1), solve(2), solve(5)], [5, 10, 68])

    def test_small(self):
        for n in range(1, 8):
            self.assertEqual(solve(n), brute(n))

    def test_large(self):
        for n in (50, 999, 19999, 20000):
            result, seconds = timed(solve, n)
            self.assertEqual(result, matrix_count(n))
            self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
