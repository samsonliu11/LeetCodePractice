import unittest

from helpers import load_solution, rng, timed

module = load_solution("1392-longest-happy-prefix.py")
solve = module.Solution().longestPrefix


class LongestHappyPrefixTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('level'), 'l')
        self.assertEqual(solve('ababab'), 'abab')

    def test_random(self):
        random = rng()
        for _ in range(4000):
            s = "".join(random.choices("ab", k=random.randint(1, 14)))
            expected = next(s[:k] for k in range(len(s) - 1, -1, -1) if s.endswith(s[:k]))
            self.assertEqual(solve(s), expected)

    def test_large(self):
        result, seconds = timed(solve, "a" * 10**5)
        self.assertEqual(result, "a" * (10**5 - 1))
        self.assertLess(seconds, 1)
        self.assertEqual(solve("a" * 99999 + "b"), "")


if __name__ == "__main__":
    unittest.main()
