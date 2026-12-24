import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("0115-distinct-subsequences.py")
solve = module.Solution().numDistinct


def brute(s, t):
    return sum("".join(chosen) == t for chosen in combinations(s, len(t)))


class DistinctSubsequencesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve("rabbbit", "rabbit"), 3)
        self.assertEqual(solve("babgbag", "bag"), 5)
        self.assertEqual(solve("a", "ab"), 0)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            s = "".join(random.choices("abC", k=random.randint(1, 11)))
            t = "".join(random.choices("abC", k=random.randint(1, 5)))
            self.assertEqual(solve(s, t), brute(s, t), (s, t))

    def test_large(self):
        result, seconds = timed(solve, "a" * 1000, "a" * 1000)
        self.assertEqual(result, 1)
        self.assertLess(seconds, 2)
        self.assertEqual(solve("a" * 1000, "aaa"), 1000 * 999 * 998 // 6)


if __name__ == "__main__":
    unittest.main()
