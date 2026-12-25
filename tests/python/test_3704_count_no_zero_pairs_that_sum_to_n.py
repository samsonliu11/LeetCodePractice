import unittest

from helpers import load_solution

module = load_solution("3704-count-no-zero-pairs-that-sum-to-n.py")
solve = module.Solution().countNoZeroPairs


class CountNoZeroPairsThatSumToNTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2), 1)
        self.assertEqual(solve(3), 2)
        self.assertEqual(solve(11), 8)

    def test_small(self):
        plain = ["0" not in str(x) for x in range(3000)]
        for n in [*range(2, 400), *range(980, 1130), 1999, 2000, 2001, 2999]:
            self.assertEqual(solve(n), sum(plain[a] and plain[n - a] for a in range(1, n)))

    def test_limit(self):
        self.assertGreater(solve(10**15), 0)


if __name__ == "__main__":
    unittest.main()
