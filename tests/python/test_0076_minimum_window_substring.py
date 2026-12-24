import unittest
from collections import Counter

from helpers import load_solution, rng, timed

module = load_solution("0076-minimum-window-substring.py")
solve = module.Solution().minWindow


def brute(s, t):
    need = Counter(t)
    for length in range(len(t), len(s) + 1):
        windows = [s[i:i + length] for i in range(len(s) - length + 1) if not need - Counter(s[i:i + length])]
        if windows:
            return windows
    return [""]


class MinimumWindowSubstringTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve("ADOBECODEBANC", "ABC"), "BANC")
        self.assertEqual(solve("a", "a"), "a")
        self.assertEqual(solve("a", "aa"), "")
        self.assertEqual(solve("aA", "A"), "A")

    def test_random(self):
        random = rng()
        for _ in range(3000):
            s = "".join(random.choices("abC", k=random.randint(1, 14)))
            t = "".join(random.choices("abC", k=random.randint(1, 5)))
            # The statement promises uniqueness; without it, any shortest window is acceptable.
            self.assertIn(solve(s, t), brute(s, t), (s, t))

    def test_large(self):
        s = "a" * 50000 + "b" * 50000
        result, seconds = timed(solve, s, "a" * 25000 + "b" * 25000)
        self.assertEqual(result, "a" * 25000 + "b" * 25000)
        self.assertLess(seconds, 1)
        self.assertEqual(solve("a" * 100000, "a" * 99999 + "z"), "")


if __name__ == "__main__":
    unittest.main()
