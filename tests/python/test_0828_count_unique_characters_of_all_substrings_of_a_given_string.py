import unittest

from helpers import load_solution, rng, timed

module = load_solution("0828-count-unique-characters-of-all-substrings-of-a-given-string.py")
solve = module.Solution().uniqueLetterString


def brute(s):
    return sum(sum(part.count(letter) == 1 for letter in part)
               for i in range(len(s)) for part in (s[i:j] for j in range(i + 1, len(s) + 1)))


class CountUniqueCharactersOfAllSubstringsOfAGivenStringTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('ABC'), 10)
        self.assertEqual(solve('ABA'), 8)
        self.assertEqual(solve('LEETCODE'), 92)

    def test_random(self):
        random = rng()
        for _ in range(1000):
            s = "".join(random.choices("ABCD", k=random.randint(1, 14)))
            self.assertEqual(solve(s), brute(s), s)

    def test_large(self):
        result, seconds = timed(solve, "A" * 10**5)
        self.assertEqual(result, 10**5)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
