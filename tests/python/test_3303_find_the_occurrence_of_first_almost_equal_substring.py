import unittest

from helpers import load_solution, rng, timed

module = load_solution("3303-find-the-occurrence-of-first-almost-equal-substring.py")
solve = module.Solution().minStartingIndex


class FindTheOccurrenceOfFirstAlmostEqualSubstringTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abcdefg', 'bcdffg'), 1)
        self.assertEqual(solve('ababbababa', 'bacaba'), 4)
        self.assertEqual(solve('abcd', 'dba'), -1)
        self.assertEqual(solve('dde', 'd'), 0)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            s = "".join(random.choices("abc", k=random.randint(2, 14)))
            pattern = "".join(random.choices("abc", k=random.randint(1, min(len(s) - 1, 6))))
            m = len(pattern)
            expected = next((i for i in range(len(s) - m + 1)
                             if sum(a != b for a, b in zip(s[i:i + m], pattern)) <= 1), -1)
            self.assertEqual(solve(s, pattern), expected)

    def test_large(self):
        result, seconds = timed(solve, "a" * 100000, "a" * 49998 + "bb")
        self.assertEqual(result, -1)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
