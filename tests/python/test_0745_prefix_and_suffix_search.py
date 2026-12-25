import unittest

from helpers import load_solution, rng, timed

module = load_solution("0745-prefix-and-suffix-search.py")


class PrefixAndSuffixSearchTest(unittest.TestCase):
    def test_examples(self):
        words = module.WordFilter(["apple"])
        self.assertEqual(words.f("a", "e"), 0)
        self.assertEqual(words.f("apple", "apple"), 0)
        self.assertEqual(words.f("e", "a"), -1)

    def test_random(self):
        random = rng()
        for _ in range(200):
            words = ["".join(random.choices("ab", k=random.randint(1, 7))) for _ in range(12)]
            index = module.WordFilter(words)
            for _ in range(40):
                pref, suff = ("".join(random.choices("ab", k=random.randint(1, 4))) for _ in "ps")
                expected = max((i for i, word in enumerate(words)
                                if word.startswith(pref) and word.endswith(suff)), default=-1)
                self.assertEqual(index.f(pref, suff), expected)

    def test_large(self):
        random = rng()
        words = ["".join(random.choices("abcdefghij", k=7)) for _ in range(10**4)]
        index, seconds = timed(module.WordFilter, words)
        self.assertLess(seconds, 4)
        self.assertGreaterEqual(min(index.f(word[:3], word[3:]) for word in words), 0)


if __name__ == "__main__":
    unittest.main()
