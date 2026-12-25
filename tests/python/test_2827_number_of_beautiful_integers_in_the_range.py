import unittest

from helpers import load_solution, rng, timed

module = load_solution("2827-number-of-beautiful-integers-in-the-range.py")
solve = module.Solution().numberOfBeautifulIntegers


class NumberOfBeautifulIntegersInTheRangeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(10, 20, 3), 2)
        self.assertEqual(solve(1, 10, 1), 1)
        self.assertEqual(solve(5, 5, 2), 0)

    def test_random(self):
        random = rng()
        for _ in range(200):
            low, high = sorted(random.randint(1, 5000) for _ in range(2))
            k = random.randint(1, 20)
            expected = sum(x % k == 0 and 2 * sum(int(c) % 2 for c in str(x)) == len(str(x)) for x in range(low, high + 1))
            self.assertEqual(solve(low, high, k), expected)

    def test_large(self):
        _, seconds = timed(solve, 1, 10**9, 19)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
