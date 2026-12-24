import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("0301-remove-invalid-parentheses.py")
solve = module.Solution().removeInvalidParentheses


def valid(text):
    depth = 0
    for letter in text:
        depth += (letter == "(") - (letter == ")")
        if depth < 0:
            return False
    return depth == 0


def brute(s):
    for size in range(len(s), -1, -1):
        found = {text for text in map("".join, combinations(s, size)) if valid(text)}
        if found:
            return found


class RemoveInvalidParenthesesTest(unittest.TestCase):
    def test_examples(self):
        self.assertCountEqual(solve("()())()"), ["(())()", "()()()"])
        self.assertCountEqual(solve("(a)())()"), ["(a())()", "(a)()()"])
        self.assertEqual(solve(")("), [""])
        self.assertEqual(solve("x"), ["x"])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            s = "".join(random.choices(random.choice(("()", "()a", "(()", "())b")), k=random.randint(1, 10)))
            # Comparing with a set also proves that no duplicates are returned.
            self.assertCountEqual(solve(s), brute(s), s)

    def test_large(self):
        for s in ("(" * 20 + "abcde", ")(" * 10 + "abcde", "()" * 5 + ")" * 5 + "(" * 5, "())" * 6 + "()"):
            result, seconds = timed(solve, s)
            self.assertTrue(all(map(valid, result)))
            self.assertEqual(len(set(result)), len(result))
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
