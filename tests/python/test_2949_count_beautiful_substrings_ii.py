import unittest

from helpers import load_solution, rng

module = load_solution("2949-count-beautiful-substrings-ii.py")
solve = module.Solution().beautifulSubstrings


class CountBeautifulSubstringsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('baeyh', 2), 2)
        self.assertEqual(solve('abba', 1), 3)
        self.assertEqual(solve('bcdf', 1), 0)

    def test_random(self):
        random = rng()
        for _ in range(600):
            s = "".join(random.choices("abce", k=random.randint(1, 25)))
            k = random.randint(1, 18)
            expected = 0
            for i in range(len(s)):
                for j in range(i + 1, len(s) + 1):
                    vowels = sum(c in "aeiou" for c in s[i:j])
                    expected += 2 * vowels == j - i and vowels * vowels % k == 0
            self.assertEqual(solve(s, k), expected)


if __name__ == "__main__":
    unittest.main()
