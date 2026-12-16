import re
import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0010-regular-expression-matching.py").Solution


def random_pattern(r):
    tokens = ["a", "b", ".", "a*", "b*", ".*"]
    p = ""
    for _ in range(r.randint(1, 8)):
        token = r.choice(tokens)
        if len(p) + len(token) > 20:
            break
        p += token
    return p


class TestRegularExpressionMatching(unittest.TestCase):
    def test_examples(self):
        self.assertFalse(Solution().isMatch("aa", "a"))
        self.assertTrue(Solution().isMatch("aa", "a*"))
        self.assertTrue(Solution().isMatch("ab", ".*"))

    def test_edge_cases(self):
        self.assertTrue(Solution().isMatch("aab", "c*a*b"))
        self.assertFalse(Solution().isMatch("mississippi", "mis*is*p*."))
        self.assertTrue(Solution().isMatch("a", "ab*"))
        self.assertFalse(Solution().isMatch("ab", ".*c"))
        self.assertTrue(Solution().isMatch("aaa", "a*a"))
        self.assertFalse(Solution().isMatch("a", ".*..a*"))
        self.assertTrue(Solution().isMatch("a", "a*a*a*a*"))

    def test_random_against_re(self):
        r = rng(10)
        for _ in range(5000):
            s = "".join(r.choice("ab") for _ in range(r.randint(1, 8)))
            p = random_pattern(r)
            self.assertEqual(Solution().isMatch(s, p), re.fullmatch(p, s) is not None, (s, p))

    def test_max_constraints(self):
        s = "a" * 20

        def workload():
            out = []
            for _ in range(2000):
                out.append(Solution().isMatch(s, "a*a*a*a*a*a*a*a*a*b"))
                out.append(Solution().isMatch(s, ".*.*.*.*.*.*.*.*.*.*"))
            return out

        out, seconds = timed(workload)
        self.assertEqual(out[:2], [False, True])
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
