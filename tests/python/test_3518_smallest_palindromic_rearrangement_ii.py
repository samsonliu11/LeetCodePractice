import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("3518-smallest-palindromic-rearrangement-ii.py")
solve = module.Solution().smallestPalindrome


class SmallestPalindromicRearrangementIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abba', 2), 'baab')
        self.assertEqual(solve('aa', 2), '')
        self.assertEqual(solve('bacab', 1), 'abcba')

    def test_random(self):
        random = rng()
        for _ in range(250):
            left = "".join(random.choices("abc", k=random.randint(0, 5)))
            s = left + random.choice(["", "a", "b"]) + left[::-1]
            if not s:
                continue
            half, middle = len(s) // 2, s[len(s) // 2] if len(s) % 2 else ""
            ordered = sorted(set(permutations(s[:half])))
            for k in range(1, len(ordered) + 2):
                expected = ""
                if k <= len(ordered):
                    part = "".join(ordered[k - 1])
                    expected = part + middle + part[::-1]
                self.assertEqual(solve(s, k), expected)

    def test_large(self):
        left = "abcdefghijklmnopqrstuvwxyz" * 192
        result, seconds = timed(solve, left + left[::-1], 10**6)
        self.assertEqual(sorted(result), sorted(left + left))
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
