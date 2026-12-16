import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0005-longest-palindromic-substring.py").Solution


def brute_length(s):
    best = 0
    for i in range(len(s)):
        for j in range(i + 1, len(s) + 1):
            if j - i > best and s[i:j] == s[i:j][::-1]:
                best = j - i
    return best


class TestLongestPalindrome(unittest.TestCase):
    def check(self, s, expected_length):
        got = Solution().longestPalindrome(s)
        self.assertEqual(len(got), expected_length, (s, got))
        self.assertEqual(got, got[::-1])
        self.assertIn(got, s)

    def test_examples(self):
        self.assertIn(Solution().longestPalindrome("babad"), ("bab", "aba"))
        self.assertEqual(Solution().longestPalindrome("cbbd"), "bb")

    def test_edge_cases(self):
        self.assertEqual(Solution().longestPalindrome("a"), "a")
        self.check("ab", 1)
        self.assertEqual(Solution().longestPalindrome("racecar"), "racecar")
        self.assertEqual(Solution().longestPalindrome("abacdfgdcaba"), "aba")
        self.assertEqual(Solution().longestPalindrome("1aA1A"), "A1A")
        self.assertEqual(Solution().longestPalindrome("xabbay"), "abba")

    def test_random_against_brute(self):
        r = rng(5)
        for _ in range(3000):
            s = "".join(r.choice("ab1"[: r.randint(1, 3)]) for _ in range(r.randint(1, 14)))
            self.check(s, brute_length(s))

    def test_max_constraints(self):
        r = rng(1)
        cases = ["a" * 1000, "ab" * 500, "".join(r.choice("ab") for _ in range(1000))]

        def workload():
            return [Solution().longestPalindrome(s) for _ in range(50) for s in cases]

        out, seconds = timed(workload)
        self.assertEqual(out[0], "a" * 1000)
        self.assertEqual(len(out[1]), 999)
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
