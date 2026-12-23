import unittest

from helpers import load_solution, rng, timed

module = load_solution("0140-word-break-ii.py")
solve = module.Solution().wordBreak


def brute(s, words):
    if not s:
        return [[]]
    return [[word] + rest for word in words if s.startswith(word) for rest in brute(s[len(word):], words)]


class WordBreakIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertCountEqual(solve("catsanddog", ["cat", "cats", "and", "sand", "dog"]),
                              ["cats and dog", "cat sand dog"])
        self.assertCountEqual(solve("pineapplepenapple", ["apple", "pen", "applepen", "pine", "pineapple"]),
                              ["pine apple pen apple", "pineapple pen apple", "pine applepen apple"])
        self.assertEqual(solve("catsandog", ["cats", "dog", "sand", "and", "cat"]), [])

    def test_random(self):
        random = rng()
        for _ in range(2000):
            s = "".join(random.choices("ab", k=random.randint(1, 9)))
            words = list({"".join(random.choices("ab", k=random.randint(1, 4))) for _ in range(random.randint(1, 8))})
            self.assertCountEqual(solve(s, words), [" ".join(parts) for parts in brute(s, words)])

    def test_large(self):
        # Nearly 2^16 answers, approaching the guaranteed output bound.
        result, seconds = timed(solve, "a" * 17, ["a" * length for length in range(1, 11)])
        self.assertGreater(len(result), 60000)
        self.assertEqual(len(set(result)), len(result))
        self.assertLess(seconds, 2)
        self.assertEqual(solve("a" * 19 + "b", ["a" * length for length in range(1, 11)]), [])


if __name__ == "__main__":
    unittest.main()
