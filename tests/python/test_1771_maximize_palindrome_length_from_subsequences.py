import unittest

from helpers import load_solution, rng, timed

module = load_solution("1771-maximize-palindrome-length-from-subsequences.py")
solve = module.Solution().longestPalindrome


def subsequences(word):
    return {"".join(c for i, c in enumerate(word) if mask >> i & 1) for mask in range(1, 1 << len(word))}


def brute(word1, word2):
    return max((len(a + b) for a in subsequences(word1) for b in subsequences(word2) if a + b == (a + b)[::-1]), default=0)


class MaximizePalindromeLengthFromSubsequencesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve("cacb", "cbba"), 5)
        self.assertEqual(solve("ab", "ab"), 3)
        self.assertEqual(solve("aa", "bb"), 0)

    def test_random(self):
        random = rng()
        for _ in range(600):
            letters = "abcd"[:random.randint(1, 4)]
            a, b = ("".join(random.choices(letters, k=random.randint(1, 6))) for _ in range(2))
            self.assertEqual(solve(a, b), brute(a, b), (a, b))

    def test_large(self):
        result, seconds = timed(solve, "a" * 1000, "a" * 1000)
        self.assertEqual(result, 2000)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
