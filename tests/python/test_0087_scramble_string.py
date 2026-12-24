import unittest
from functools import cache

from helpers import load_solution, rng, timed

module = load_solution("0087-scramble-string.py")
solve = module.Solution().isScramble


@cache
def scrambles(s):
    if len(s) == 1:
        return frozenset([s])
    return frozenset(text for i in range(1, len(s)) for x in scrambles(s[:i]) for y in scrambles(s[i:])
                     for text in (x + y, y + x))


class ScrambleStringTest(unittest.TestCase):
    def test_examples(self):
        self.assertTrue(solve("great", "rgeat"))
        self.assertFalse(solve("abcde", "caebd"))
        self.assertTrue(solve("a", "a"))
        self.assertFalse(solve("a", "b"))

    def test_random(self):
        random = rng()
        outcomes = set()
        for _ in range(3000):
            s = "".join(random.choices("abcdef"[:random.randint(1, 6)], k=random.randint(1, 7)))
            t = "".join(random.sample(s, len(s)))
            expected = t in scrambles(s)
            outcomes.add(expected)
            self.assertEqual(solve(s, t), expected, (s, t))
        self.assertEqual(outcomes, {False, True})

    def test_large(self):
        s = "abcdefghijklmnopqrstuvwxyzabcd"
        result, seconds = timed(solve, s, s[::-1])
        self.assertTrue(result)
        self.assertLess(seconds, 0.5)
        self.assertFalse(solve("ab" * 15, "ab" * 14 + "aa"))


if __name__ == "__main__":
    unittest.main()
