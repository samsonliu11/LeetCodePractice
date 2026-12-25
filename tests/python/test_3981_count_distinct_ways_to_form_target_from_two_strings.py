import unittest

from helpers import load_solution, rng, timed

module = load_solution("3981-count-distinct-ways-to-form-target-from-two-strings.py")
solve = module.Solution().interleaveCharacters


class CountDistinctWaysToFormTargetFromTwoStringsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abc', 'bac', 'abc'), 5)
        self.assertEqual(solve('cd', 'cd', 'ccd'), 4)
        self.assertEqual(solve('xy', 'xy', 'xyxy'), 2)
        self.assertEqual(solve('ab', 'cde', 'ace'), 1)

    def test_random(self):
        random = rng()

        def count(a, b, t, used):
            if not t:
                return used == 3
            total = 0
            for i, c in enumerate(a):
                total += c == t[0] and count(a[i + 1:], b, t[1:], used | 1)
            for i, c in enumerate(b):
                total += c == t[0] and count(a, b[i + 1:], t[1:], used | 2)
            return total

        for _ in range(500):
            a, b, t = ("".join(random.choices("ab", k=random.randint(1, 6))) for _ in range(3))
            self.assertEqual(solve(a, b, t), count(a, b, t, 0))

    def test_large(self):
        _, seconds = timed(solve, "a" * 100, "a" * 100, "a" * 100)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
