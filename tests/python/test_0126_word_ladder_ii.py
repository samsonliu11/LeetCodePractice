import unittest

from helpers import load_solution, rng, timed

module = load_solution("0126-word-ladder-ii.py")
solve = module.Solution().findLadders


def brute(begin, end, words):
    """Grows every simple path one word at a time until some reach the end."""
    paths = [[begin]]
    while paths:
        done = [path for path in paths if path[-1] == end]
        if done:
            return done
        paths = [path + [word] for path in paths for word in words
                 if word not in path and sum(a != b for a, b in zip(path[-1], word)) == 1]
    return []


class WordLadderIiTest(unittest.TestCase):
    def test_examples(self):
        words = ["hot", "dot", "dog", "lot", "log", "cog"]
        self.assertCountEqual(solve("hit", "cog", words),
                              [["hit", "hot", "dot", "dog", "cog"], ["hit", "hot", "lot", "log", "cog"]])
        self.assertEqual(solve("hit", "cog", words[:-1]), [])
        self.assertEqual(solve("a", "c", ["a", "b", "c"]), [["a", "c"]])

    def test_random(self):
        random = rng()
        for _ in range(800):
            length = random.randint(1, 3)
            words = list({"".join(random.choices("abc", k=length)) for _ in range(random.randint(1, 10))})
            begin, end = "".join(random.choices("abc", k=length)), random.choice(words)
            if begin != end:
                self.assertCountEqual(solve(begin, end, words), brute(begin, end, words))

    def test_large(self):
        # 3^5 words over a small alphabet plus unreachable padding: 5! shortest ladders.
        words = [a + b + c + d + e for a in "abc" for b in "abc" for c in "abc" for d in "abc" for e in "abc"]
        words += ["zz" + a + b + "z" for a in "defghijklmnopqrs" for b in "defghijklmnopqrs"]
        result, seconds = timed(solve, "aaaaa", "bbbbb", words[:500])
        self.assertEqual(len(result), 120)
        self.assertEqual(len(set(map(tuple, result))), 120)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
