import unittest

from helpers import load_solution, rng, timed

module = load_solution("0032-longest-valid-parentheses.py")
solve = module.Solution().longestValidParentheses


def valid(text):
    while "()" in text:
        text = text.replace("()", "")
    return not text


def brute(s):
    return max(j - i for i in range(len(s) + 1) for j in range(i, len(s) + 1) if valid(s[i:j]))


class LongestValidParenthesesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('(()'), 2)
        self.assertEqual(solve(')()())'), 4)
        self.assertEqual(solve(''), 0)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            s = "".join(random.choices("()", k=random.randint(0, 12)))
            self.assertEqual(solve(s), brute(s), s)

    def test_large(self):
        n = 15000
        for s, expected in ("(" * n + ")" * n, 2 * n), (")" * n + "(" * n, 0), ("()" * n, 2 * n):
            result, seconds = timed(solve, s)
            self.assertEqual(result, expected)
            self.assertLess(seconds, 0.5)


if __name__ == "__main__":
    unittest.main()
