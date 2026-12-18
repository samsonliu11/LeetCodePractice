import fnmatch
import unittest
from functools import lru_cache

from helpers import load_solution, rng, timed

Solution = load_solution("0044-wildcard-matching.py").Solution


def brute(s, p):
    @lru_cache(maxsize=None)
    def go(i, j):
        if j == len(p):
            return i == len(s)
        if p[j] == "*":
            return go(i, j + 1) or (i < len(s) and go(i + 1, j))
        return i < len(s) and p[j] in ("?", s[i]) and go(i + 1, j + 1)

    return go(0, 0)


class TestWildcardMatching(unittest.TestCase):
    def test_examples(self):
        self.assertFalse(Solution().isMatch("aa", "a"))
        self.assertTrue(Solution().isMatch("aa", "*"))
        self.assertFalse(Solution().isMatch("cb", "?a"))

    def test_edge_cases(self):
        self.assertTrue(Solution().isMatch("", ""))
        self.assertTrue(Solution().isMatch("", "***"))
        self.assertFalse(Solution().isMatch("", "?"))
        self.assertFalse(Solution().isMatch("a", ""))
        self.assertTrue(Solution().isMatch("adceb", "*a*b"))
        self.assertFalse(Solution().isMatch("acdcb", "a*c?b"))
        self.assertTrue(Solution().isMatch("abcabczzzde", "*abc???de*"))

    def test_random_against_brute(self):
        r = rng(44)
        for _ in range(4000):
            s = "".join(r.choice("ab") for _ in range(r.randint(0, 8)))
            p = "".join(r.choice("ab?*") for _ in range(r.randint(0, 8)))
            expected = brute(s, p)
            self.assertEqual(Solution().isMatch(s, p), expected, (s, p))
            self.assertEqual(expected, fnmatch.fnmatchcase(s, p.replace("[", "")), (s, p))

    def test_max_constraints(self):
        s = "a" * 2000
        p = "*" + "a" * 999 + "*" + "a" * 999 + "b"

        def workload():
            return [Solution().isMatch(s, p), Solution().isMatch(s, "*" * 2000), Solution().isMatch(s, "?" * 2000)]

        out, seconds = timed(workload)
        self.assertEqual(out, [False, True, True])
        self.assertLess(seconds, 3.0)


if __name__ == "__main__":
    unittest.main()
