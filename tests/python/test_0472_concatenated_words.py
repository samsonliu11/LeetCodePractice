import unittest

from helpers import load_solution, rng, timed

module = load_solution("0472-concatenated-words.py")
solve = module.Solution().findAllConcatenatedWordsInADict


def brute(words):
    def pieces(text):
        if not text:
            return 0
        counts = [1 + rest for word in words if text.startswith(word) and (rest := pieces(text[len(word):])) is not None]
        return max(counts, default=None)
    return [word for word in words if pieces(word) >= 2]


class ConcatenatedWordsTest(unittest.TestCase):
    def test_examples(self):
        words = ["cat", "cats", "catsdogcats", "dog", "dogcatsdog", "hippopotamuses", "rat", "ratcatdogcat"]
        self.assertCountEqual(solve(words), ["catsdogcats", "dogcatsdog", "ratcatdogcat"])
        self.assertEqual(solve(["cat", "dog", "catdog"]), ["catdog"])
        self.assertEqual(solve(["a"]), [])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            words = list({"".join(random.choices("ab", k=random.randint(1, 7))) for _ in range(random.randint(1, 10))})
            self.assertCountEqual(solve(words), brute(words), words)

    def test_large(self):
        # Highly ambiguous prefixes that all fail on the last letter.
        words = ["a" * length for length in range(1, 30)]
        words += ["a" * 27 + x + y + "z" for x in "bcdefghijklmnopqrstuvwxy" for y in "bcdefghijklmnopqrstuvwxy"]
        words += ["b" * 5 + f"{i:025b}".replace("0", "a").replace("1", "c") for i in range(2700)]
        result, seconds = timed(solve, words)
        self.assertCountEqual(result, ["a" * length for length in range(2, 30)])
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
