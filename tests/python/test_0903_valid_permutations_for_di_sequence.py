import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("0903-valid-permutations-for-di-sequence.py")
solve = module.Solution().numPermsDISequence


def brute(s):
    return sum(all((a > b) == (c == "D") for a, b, c in zip(p, p[1:], s))
               for p in permutations(range(len(s) + 1)))


class ValidPermutationsForDiSequenceTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('DID'), 5)
        self.assertEqual(solve('D'), 1)

    def test_random(self):
        random = rng()
        for _ in range(60):
            s = "".join(random.choices("DI", k=random.randint(1, 6)))
            self.assertEqual(solve(s), brute(s), s)

    def test_large(self):
        self.assertEqual(solve("I" * 200), 1)
        result, seconds = timed(solve, "DI" * 100)
        self.assertTrue(0 <= result < 10**9 + 7)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
