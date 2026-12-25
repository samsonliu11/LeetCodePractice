import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("2484-count-palindromic-subsequences.py")
solve = module.Solution().countPalindromes


class CountPalindromicSubsequencesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('103301'), 2)
        self.assertEqual(solve('0000000'), 21)
        self.assertEqual(solve('9999900000'), 2)

    def test_random(self):
        random = rng()
        for _ in range(300):
            s = "".join(random.choices("012", k=random.randint(1, 12)))
            expected = sum(t == t[::-1] for t in combinations(s, 5))
            self.assertEqual(solve(s), expected)

    def test_large(self):
        result, seconds = timed(solve, "7" * 10000)
        n = 10000
        self.assertEqual(result, n * (n - 1) * (n - 2) * (n - 3) * (n - 4) // 120 % (10**9 + 7))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
