import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("1830-minimum-number-of-operations-to-make-string-sorted.py")
solve = module.Solution().makeStringSorted


class MinimumNumberOfOperationsToMakeStringSortedTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('cba'), 5)
        self.assertEqual(solve('aabaa'), 2)

    def test_random(self):
        random = rng()
        for _ in range(250):
            s = "".join(random.choices("abcz", k=random.randint(1, 7)))
            ranked = sorted(set(permutations(s)))
            self.assertEqual(solve(s), ranked.index(tuple(s)), s)

    def test_large(self):
        result, seconds = timed(solve, "zyxwvutsrqponmlkjihgfedcba" * 115)
        self.assertTrue(0 <= result < 10**9 + 7)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
