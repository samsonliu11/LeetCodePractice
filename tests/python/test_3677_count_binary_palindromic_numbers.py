import unittest

from helpers import load_solution

module = load_solution("3677-count-binary-palindromic-numbers.py")
solve = module.Solution().countBinaryPalindromes


class CountBinaryPalindromicNumbersTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(9), 6)
        self.assertEqual(solve(0), 1)

    def test_small(self):
        count = 0
        for n in range(5000):
            count += f"{n:b}" == f"{n:b}"[::-1]
            self.assertEqual(solve(n), count)


if __name__ == "__main__":
    unittest.main()
