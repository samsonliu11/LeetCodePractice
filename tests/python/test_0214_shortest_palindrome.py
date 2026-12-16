import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0214-shortest-palindrome.py").Solution


def brute(s):
    for k in range(len(s), -1, -1):
        prefix = s[:k]
        if prefix == prefix[::-1]:
            return s[k:][::-1] + s
    return s


class TestShortestPalindrome(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().shortestPalindrome("aacecaaa"), "aaacecaaa")
        self.assertEqual(Solution().shortestPalindrome("abcd"), "dcbabcd")

    def test_edge_cases(self):
        self.assertEqual(Solution().shortestPalindrome(""), "")
        self.assertEqual(Solution().shortestPalindrome("a"), "a")
        self.assertEqual(Solution().shortestPalindrome("aa"), "aa")
        self.assertEqual(Solution().shortestPalindrome("ab"), "bab")
        self.assertEqual(Solution().shortestPalindrome("aabba"), "abbaabba")

    def test_random_against_brute(self):
        r = rng(214)
        for _ in range(4000):
            s = "".join(r.choice("abc"[: r.randint(1, 3)]) for _ in range(r.randint(0, 15)))
            self.assertEqual(Solution().shortestPalindrome(s), brute(s), s)

    def test_max_constraints(self):
        cases = ["a" * 50000, "a" * 24999 + "b" + "a" * 25000, "ab" * 25000]

        def workload():
            return [Solution().shortestPalindrome(s) for s in cases]

        out, seconds = timed(workload)
        self.assertEqual(out[0], cases[0])
        self.assertEqual(len(out[1]), 50001)
        self.assertEqual(out[2], "b" + cases[2])
        self.assertLess(seconds, 3.0)


if __name__ == "__main__":
    unittest.main()
