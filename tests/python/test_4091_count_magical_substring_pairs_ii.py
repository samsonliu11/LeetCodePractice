import unittest

from helpers import load_solution, rng, timed

module = load_solution("4091-count-magical-substring-pairs-ii.py")
solve = module.Solution().countMagicalPairs


class CountMagicalSubstringPairsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('aba'), 2)
        self.assertEqual(solve('kkk'), 4)
        self.assertEqual(solve('abcac'), 7)

    def test_random(self):
        random = rng()
        for _ in range(500):
            s = "".join(random.choices("abcd", k=random.randint(2, 12)))
            n = len(s)
            expected = sum(len(set(s[i:j + 1])) == len(set(s[j + 1:k + 1]))
                           for i in range(n) for j in range(i, n) for k in range(j + 1, n))
            self.assertEqual(solve(s), expected)

    def test_large(self):
        _, seconds = timed(solve, "abcdefghijklmnopqrstuvwxyz" * 3846)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
