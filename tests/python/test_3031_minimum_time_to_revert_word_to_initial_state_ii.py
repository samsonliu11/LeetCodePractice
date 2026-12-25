import unittest

from helpers import load_solution, rng, timed

module = load_solution("3031-minimum-time-to-revert-word-to-initial-state-ii.py")
solve = module.Solution().minimumTimeToInitialState


class MinimumTimeToRevertWordToInitialStateIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abacaba', 3), 2)
        self.assertEqual(solve('abacaba', 4), 1)
        self.assertEqual(solve('abcbabcd', 2), 4)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            word = "".join(random.choices("ab", k=random.randint(1, 14)))
            k = random.randint(1, len(word))
            expected = next(t for t in range(1, 20) if word.startswith(word[t * k:]))
            self.assertEqual(solve(word, k), expected)

    def test_large(self):
        result, seconds = timed(solve, "a" * 999999 + "b", 1)
        self.assertEqual(result, 1000000)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
