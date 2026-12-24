import unittest

from helpers import load_solution, rng, timed

module = load_solution("0233-number-of-digit-one.py")
solve = module.Solution().countDigitOne


class NumberOfDigitOneTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(13), 6)
        self.assertEqual(solve(0), 0)
        self.assertEqual(solve(10**9), 900000001)

    def test_all_small(self):
        total = 0
        for n in range(30000):
            total += str(n).count("1")
            self.assertEqual(solve(n), total)

    def test_differences(self):
        random = rng()
        for _ in range(200):
            n = random.randint(1, 10**9 - 300)
            expected = sum(str(value).count("1") for value in range(n + 1, n + 201))
            self.assertEqual(solve(n + 200) - solve(n), expected)
        self.assertLess(timed(solve, 10**9)[1], 0.1)


if __name__ == "__main__":
    unittest.main()
