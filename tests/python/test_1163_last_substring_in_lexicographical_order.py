import unittest

from helpers import load_solution, rng, timed

module = load_solution("1163-last-substring-in-lexicographical-order.py")
solve = module.Solution().lastSubstring


class LastSubstringInLexicographicalOrderTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abab'), 'bab')
        self.assertEqual(solve('leetcode'), 'tcode')

    def test_random(self):
        random = rng()
        for _ in range(5000):
            s = "".join(random.choices("abc"[:random.randint(1, 3)], k=random.randint(1, 16)))
            self.assertEqual(solve(s), max(s[i:] for i in range(len(s))), s)

    def test_large(self):
        for s, start in (("a" * 400000, 0), ("a" * 399999 + "b", 399999), ("ab" * 200000, 1)):
            result, seconds = timed(solve, s)
            self.assertEqual(result, s[start:])
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
