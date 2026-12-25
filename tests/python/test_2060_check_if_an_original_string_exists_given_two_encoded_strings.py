import unittest

from helpers import load_solution, rng, timed

module = load_solution("2060-check-if-an-original-string-exists-given-two-encoded-strings.py")
solve = module.Solution().possiblyEquals


class CheckIfAnOriginalStringExistsGivenTwoEncodedStringsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('internationalization', 'i18n'), True)
        self.assertEqual(solve('l123e', '44'), True)
        self.assertEqual(solve('a5b', 'c5b'), False)

    def test_random(self):
        random = rng()

        def expand(s):
            if not s:
                return {""}
            if s[0].isalpha():
                return {s[0] + rest for rest in expand(s[1:])}
            found, i = set(), 0
            while i < len(s) and s[i].isdigit():
                i += 1
                found |= {"?" * int(s[:i]) + rest for rest in expand(s[i:])}
            return found

        positive = 0
        for _ in range(1500):
            a, b = ("".join(random.choices("ab112", k=random.randint(1, 5))) for _ in range(2))
            if any(part.isdigit() and len(part) > 3 for s in (a, b) for part in s.replace("a", " ").replace("b", " ").split()):
                continue
            expected = any(len(x) == len(y) and all(p == q or "?" in p + q for p, q in zip(x, y))
                           for x in expand(a) for y in expand(b) if len(x) == len(y))
            positive += expected
            self.assertEqual(solve(a, b), expected)
        self.assertGreater(positive, 100)

    def test_large(self):
        _, seconds = timed(solve, "999a" * 10, "899b" * 10)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
