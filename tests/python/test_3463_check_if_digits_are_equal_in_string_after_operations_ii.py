import unittest

from helpers import load_solution, rng, timed

module = load_solution("3463-check-if-digits-are-equal-in-string-after-operations-ii.py")
solve = module.Solution().hasSameDigits


class CheckIfDigitsAreEqualInStringAfterOperationsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('3902'), True)
        self.assertEqual(solve('34789'), False)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            s = "".join(random.choices("0123456789", k=random.randint(3, 40)))
            digits = list(map(int, s))
            while len(digits) > 2:
                digits = [(a + b) % 10 for a, b in zip(digits, digits[1:])]
            self.assertEqual(solve(s), digits[0] == digits[1])

    def test_large(self):
        result, seconds = timed(solve, "7" * 100000)
        self.assertTrue(result)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
