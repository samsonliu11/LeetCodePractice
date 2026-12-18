import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0686-repeated-string-match.py").Solution


def brute(a, b):
    for k in range(1, len(b) // len(a) + 3):
        if b in a * k:
            return k
    return -1


class TestRepeatedStringMatch(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().repeatedStringMatch("abcd", "cdabcdab"), 3)
        self.assertEqual(Solution().repeatedStringMatch("a", "aa"), 2)

    def test_edge_cases(self):
        self.assertEqual(Solution().repeatedStringMatch("abc", "b"), 1)
        self.assertEqual(Solution().repeatedStringMatch("abc", "cab"), 2)
        self.assertEqual(Solution().repeatedStringMatch("abc", "acb"), -1)
        self.assertEqual(Solution().repeatedStringMatch("aaaaab", "ba"), 2)
        self.assertEqual(Solution().repeatedStringMatch("ab", "ab"), 1)

    def test_random_against_brute(self):
        r = rng(686)
        for _ in range(3000):
            a = "".join(r.choice("ab") for _ in range(r.randint(1, 5)))
            b = "".join(r.choice("ab") for _ in range(r.randint(1, 12)))
            self.assertEqual(Solution().repeatedStringMatch(a, b), brute(a, b), (a, b))

    def test_max_constraints(self):
        a = "a" * 9999 + "b"
        b = "a" * 10000
        a2 = "ab" * 5000
        b2 = ("ab" * 5000)[1:] + "a"

        def workload():
            return [Solution().repeatedStringMatch(a, b), Solution().repeatedStringMatch(a2, b2),
                    Solution().repeatedStringMatch("a" * 10000, "a" * 9999 + "b")]

        out, seconds = timed(workload)
        self.assertEqual(out, [-1, 2, -1])
        self.assertLess(seconds, 3.0)


if __name__ == "__main__":
    unittest.main()
