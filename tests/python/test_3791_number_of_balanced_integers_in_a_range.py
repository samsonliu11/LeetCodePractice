import unittest

from helpers import load_solution, rng

module = load_solution("3791-number-of-balanced-integers-in-a-range.py")
solve = module.Solution().countBalanced


class NumberOfBalancedIntegersInARangeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(1, 100), 9)
        self.assertEqual(solve(120, 129), 1)
        self.assertEqual(solve(1234, 1234), 0)

    def test_random(self):
        random = rng()
        for _ in range(300):
            low, high = sorted(random.randint(1, 20000) for _ in range(2))
            expected = sum(sum(map(int, s[::2])) == sum(map(int, s[1::2])) for s in map(str, range(low, high + 1)))
            self.assertEqual(solve(low, high), expected)

    def test_limit(self):
        self.assertGreater(solve(1, 10**15), 10**13)


if __name__ == "__main__":
    unittest.main()
