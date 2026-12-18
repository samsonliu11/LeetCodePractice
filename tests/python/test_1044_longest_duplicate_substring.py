import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("1044-longest-duplicate-substring.py").Solution


def brute_len(s):
    n = len(s)
    for length in range(n - 1, 0, -1):
        seen = set()
        for i in range(n - length + 1):
            sub = s[i:i + length]
            if sub in seen:
                return length
            seen.add(sub)
    return 0


def occurs_twice(s, t):
    first = s.find(t)
    return first >= 0 and s.find(t, first + 1) >= 0


class TestLongestDuplicateSubstring(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().longestDupSubstring("banana"), "ana")
        self.assertEqual(Solution().longestDupSubstring("abcd"), "")

    def test_edge_cases(self):
        self.assertEqual(Solution().longestDupSubstring("aa"), "a")
        self.assertEqual(Solution().longestDupSubstring("ab"), "")
        self.assertEqual(Solution().longestDupSubstring("aaaaa"), "aaaa")
        self.assertEqual(Solution().longestDupSubstring("abcabcabc"), "abcabc")

    def test_random_against_brute(self):
        r = rng(1044)
        for _ in range(1500):
            s = "".join(r.choice("abc") for _ in range(r.randint(2, 25)))
            out = Solution().longestDupSubstring(s)
            self.assertEqual(len(out), brute_len(s), s)
            if out:
                self.assertTrue(occurs_twice(s, out), (s, out))

    def test_max_constraints(self):
        r = rng(10440)
        rand = "".join(r.choice("abcdefghijklmnopqrstuvwxyz") for _ in range(3 * 10 ** 4))
        rep = "a" * (3 * 10 ** 4)
        out, seconds = timed(lambda: [Solution().longestDupSubstring(rand), Solution().longestDupSubstring(rep)])
        self.assertTrue(occurs_twice(rand, out[0]))
        self.assertEqual(len(out[1]), 3 * 10 ** 4 - 1)
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
