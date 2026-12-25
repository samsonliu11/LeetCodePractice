import unittest

from helpers import load_solution, rng, timed

module = load_solution("2301-match-substring-after-replacement.py")
solve = module.Solution().matchReplacement


class MatchSubstringAfterReplacementTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('fool3e7bar', 'leet', [['e', '3'], ['t', '7'], ['t', '8']]), True)
        self.assertEqual(solve('fooleetbar', 'f00l', [['o', '0']]), False)
        self.assertEqual(solve('Fool33tbaR', 'leetd', [['e', '3'], ['t', '7'], ['t', '8'], ['d', 'b'], ['p', 'b']]), True)

    def test_random(self):
        random = rng()
        positive = 0
        for _ in range(1500):
            s = "".join(random.choices("abc1", k=random.randint(1, 12)))
            sub = "".join(random.choices("abc1", k=random.randint(1, min(len(s), 5))))
            mappings = [random.sample("abc1", 2) for _ in range(random.randint(0, 3))]
            allowed = {(a, b) for a, b in mappings} | {(c, c) for c in "abc1"}
            expected = any(all((x, y) in allowed for x, y in zip(sub, s[i:])) for i in range(len(s) - len(sub) + 1))
            positive += expected
            self.assertEqual(solve(s, sub, mappings), expected)
        self.assertGreater(positive, 200)

    def test_large(self):
        result, seconds = timed(solve, "a" * 5000, "a" * 2499 + "b", [["b", "c"]])
        self.assertFalse(result)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
