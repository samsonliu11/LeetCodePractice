import unittest

from helpers import load_solution

module = load_solution("2376-count-special-integers.py")
solve = module.Solution().countSpecialNumbers


class CountSpecialIntegersTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(20), 19)
        self.assertEqual(solve(5), 5)
        self.assertEqual(solve(135), 110)

    def test_scan(self):
        count = 0
        for n in range(1, 30001):
            count += len(set(str(n))) == len(str(n))
            if n % 7 == 0 or n < 200:
                self.assertEqual(solve(n), count)

    def test_limit(self):
        self.assertEqual(solve(987654321) - solve(987654320), 1)
        self.assertEqual(solve(2 * 10**9), solve(1999999999))


if __name__ == "__main__":
    unittest.main()
