import unittest

from helpers import load_solution, timed

module = load_solution("3017-count-the-number-of-houses-at-a-certain-distance-ii.py")
solve = module.Solution().countOfPairs


def brute(n, x, y):
    result = [0] * n
    for a in range(1, n + 1):
        for b in range(1, n + 1):
            if a != b:
                around = 1 + min(abs(a - x) + abs(b - y), abs(a - y) + abs(b - x))
                result[min(abs(a - b), around) - 1] += 1
    return result


class CountTheNumberOfHousesAtACertainDistanceIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, 1, 3), [6, 0, 0])
        self.assertEqual(solve(5, 2, 4), [10, 8, 2, 0, 0])
        self.assertEqual(solve(4, 1, 1), [6, 4, 2, 0])

    def test_small(self):
        for n in range(2, 13):
            for x in range(1, n + 1):
                for y in range(1, n + 1):
                    self.assertEqual(solve(n, x, y), brute(n, x, y), (n, x, y))

    def test_large(self):
        result, seconds = timed(solve, 100000, 25000, 80000)
        self.assertEqual(sum(result), 100000 * 99999)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
