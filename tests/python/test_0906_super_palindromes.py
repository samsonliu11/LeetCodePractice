import unittest

from helpers import load_solution, rng, timed

module = load_solution("0906-super-palindromes.py")
solve = module.Solution().superpalindromesInRange


def is_palindrome(x):
    return str(x) == str(x)[::-1]


KNOWN = [r * r for r in range(1, 40000) if is_palindrome(r) and is_palindrome(r * r)]


class SuperPalindromesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('4', '1000'), 4)
        self.assertEqual(solve('1', '2'), 1)

    def test_random(self):
        random = rng()
        for _ in range(100):
            low, high = sorted(int(10 ** random.uniform(0, 9.2)) for _ in range(2))
            expected = sum(low <= square <= high for square in KNOWN)
            self.assertEqual(solve(str(low), str(high)), expected)

    def test_large(self):
        result, seconds = timed(solve, "1", str(10**18 - 1))
        self.assertEqual(result, 70)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
