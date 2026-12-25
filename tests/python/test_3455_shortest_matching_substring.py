import re
import unittest

from helpers import load_solution, rng, timed

module = load_solution("3455-shortest-matching-substring.py")
solve = module.Solution().shortestMatchingSubstring


class ShortestMatchingSubstringTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abaacbaecebce', 'ba*c*ce'), 8)
        self.assertEqual(solve('baccbaadbc', 'cc*baa*adb'), -1)
        self.assertEqual(solve('a', '**'), 0)
        self.assertEqual(solve('madlogic', '*adlogi*'), 6)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            s = "".join(random.choices("ab", k=random.randint(1, 10)))
            parts = ["".join(random.choices("ab", k=random.randint(0, 3))) for _ in range(3)]
            shape = re.compile(".*".join(parts))
            expected = min((j - i for i in range(len(s) + 1) for j in range(i, len(s) + 1) if shape.fullmatch(s[i:j])),
                           default=-1)
            self.assertEqual(solve(s, "*".join(parts)), expected)

    def test_large(self):
        result, seconds = timed(solve, "a" * 100000, "a" * 30000 + "*" + "a" * 30000 + "*" + "a" * 30000)
        self.assertEqual(result, 90000)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
