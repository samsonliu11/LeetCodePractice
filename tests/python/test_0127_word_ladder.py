import unittest
from collections import deque

from helpers import load_solution, rng, timed

module = load_solution("0127-word-ladder.py")
solve = module.Solution().ladderLength


def brute(begin, end, words):
    lengths, pending = {begin: 1}, deque([begin])
    while pending:
        word = pending.popleft()
        for other in words:
            if other not in lengths and sum(a != b for a, b in zip(word, other)) == 1:
                lengths[other] = lengths[word] + 1
                pending.append(other)
    return lengths.get(end, 0)


class WordLadderTest(unittest.TestCase):
    def test_examples(self):
        words = ["hot", "dot", "dog", "lot", "log", "cog"]
        self.assertEqual(solve("hit", "cog", words), 5)
        self.assertEqual(solve("hit", "cog", words[:-1]), 0)
        self.assertEqual(solve("a", "c", ["c"]), 2)

    def test_random(self):
        random = rng()
        for _ in range(4000):
            length = random.randint(1, 4)
            words = list({"".join(random.choices("abc", k=length)) for _ in range(random.randint(1, 25))})
            begin, end = "".join(random.choices("abc", k=length)), random.choice(words)
            if begin != end:
                self.assertEqual(solve(begin, end, words), brute(begin, end, words), (begin, end, words))

    def test_large(self):
        # A Gray-code-like chain forces thousands of layers.
        letters, chain = "abcdefghijklmnopqrstuvwxyz", []
        for i in range(2500):
            high, low = divmod(i, 25)
            row = low if high % 2 == 0 else 24 - low
            chain.append("aaaaaa" + letters[high // 25] * 2 + letters[high % 25] + letters[row])
        words = sorted(set(chain))
        result, seconds = timed(solve, chain[0], chain[-1], words)
        self.assertEqual(result, brute(chain[0], chain[-1], words))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
