import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("0943-find-the-shortest-superstring.py")
solve = module.Solution().shortestSuperstring


def brute(words):
    """Length of the best superstring over all orders, merging as far as possible."""
    best = sum(map(len, words))
    for order in permutations(words):
        text = order[0]
        for word in order[1:]:
            text += next(word[k:] for k in range(len(word), -1, -1) if text.endswith(word[:k]))
        best = min(best, len(text))
    return best


def reduced(words):
    return [w for w in dict.fromkeys(words) if not any(w != other and w in other for other in words)]


class FindTheShortestSuperstringTest(unittest.TestCase):
    def check(self, words, length):
        result = solve(words)
        self.assertEqual(len(result), length, words)
        self.assertTrue(all(word in result for word in words))

    def test_examples(self):
        self.check(["alex", "loves", "leetcode"], 17)
        self.check(["catg", "ctaagt", "gcta", "ttca", "atgcatc"], 16)
        self.check(["a"], 1)

    def test_random(self):
        random = rng()
        for _ in range(400):
            words = reduced(["".join(random.choices("ab", k=random.randint(1, 6))) for _ in range(random.randint(1, 6))])
            self.check(words, brute(words))

    def test_large(self):
        base = "abcdefghijklmnopqrstuvwxyzabcdefgh"
        # Shifted windows of one text overlap in a single long chain.
        words = [base[i:i + 20] for i in range(12)]
        result, seconds = timed(solve, words[::-1])
        self.assertEqual(result, base[:31])
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
