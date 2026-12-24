import unittest
from collections import Counter
from itertools import combinations_with_replacement

from helpers import load_solution, rng, timed

module = load_solution("0691-stickers-to-spell-word.py")
solve = module.Solution().minStickers


def brute(stickers, target):
    if not set(target) <= set("".join(stickers)):
        return -1
    for size in range(1, len(target) + 1):
        for chosen in combinations_with_replacement(stickers, size):
            if not Counter(target) - Counter("".join(chosen)):
                return size


class StickersToSpellWordTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(["with", "example", "science"], "thehat"), 3)
        self.assertEqual(solve(["notice", "possible"], "basicbasic"), -1)
        self.assertEqual(solve(["a"], "aaa"), 3)

    def test_random(self):
        random = rng()
        for _ in range(1000):
            stickers = ["".join(random.choices("abcd", k=random.randint(1, 4))) for _ in range(random.randint(1, 4))]
            target = "".join(random.choices("abcd", k=random.randint(1, 6)))
            self.assertEqual(solve(stickers, target), brute(stickers, target), (stickers, target))

    def test_large(self):
        random = rng()
        # Far denser than the promised word pairs: distinct letters and random stickers.
        letters = "abcdefghijklmno"
        stickers = ["".join(random.sample(letters, 4)) for _ in range(50)]
        result, seconds = timed(solve, stickers, letters)
        self.assertGreaterEqual(result, 4)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
