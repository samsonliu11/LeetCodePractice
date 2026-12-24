import unittest

from helpers import load_solution, timed

module = load_solution("0440-k-th-smallest-in-lexicographical-order.py")
solve = module.Solution().findKthNumber


class KThSmallestInLexicographicalOrderTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(13, 2), 10)
        self.assertEqual(solve(1, 1), 1)

    def test_all_small(self):
        for n in (*range(1, 130), 999, 1000, 1001, 2345):
            for k, expected in enumerate(sorted(range(1, n + 1), key=str), 1):
                self.assertEqual(solve(n, k), expected)

    def test_large(self):
        # Order of a few extreme ranks follows directly from the prefix structure.
        self.assertEqual(solve(10**9, 10), 10**9)
        self.assertEqual(solve(10**9, 11), 100000001)
        self.assertEqual(solve(10**9, 10**9), 999999999)
        self.assertLess(timed(solve, 10**9, 10**9)[1], 0.1)


if __name__ == "__main__":
    unittest.main()
