import unittest

from helpers import load_solution, timed

module = load_solution("4081-prime-subset-selection-ii.py")
solve = module.Solution().maxPrimeSubset


class PrimeSubsetSelectionIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(7, 20), [2, 3, 5, 7])
        self.assertEqual(solve(15, 18), [5, 13])
        self.assertEqual(solve(5, 1), [])

    def test_small(self):
        primes = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29]
        for n in range(1, 31, 2):
            usable = [p for p in primes if p <= n]
            subsets = [[p for i, p in enumerate(usable) if mask >> i & 1] for mask in range(1 << len(usable))]
            for s in range(1, 60, 3):
                expected = min((x for x in subsets if sum(x) <= s), key=lambda x: (-sum(x), len(x), x))
                self.assertEqual(solve(n, s), expected)

    def test_large(self):
        result, seconds = timed(solve, 1000, 1000)
        self.assertEqual(sum(result), 1000)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
