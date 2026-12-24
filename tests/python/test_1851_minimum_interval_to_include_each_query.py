import unittest

from helpers import load_solution, rng, timed

module = load_solution("1851-minimum-interval-to-include-each-query.py")
solve = module.Solution().minInterval


def brute(intervals, queries):
    return [min((r - l + 1 for l, r in intervals if l <= q <= r), default=-1) for q in queries]


class MinimumIntervalToIncludeEachQueryTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 4], [2, 4], [3, 6], [4, 4]], [2, 3, 4, 5]), [3, 3, 1, 4])
        self.assertEqual(solve([[2, 3], [2, 5], [1, 8], [20, 25]], [2, 19, 5, 22]), [2, -1, 4, 6])

    def test_random(self):
        random = rng()
        for _ in range(3000):
            intervals = [sorted(random.choices(range(1, 21), k=2)) for _ in range(random.randint(1, 10))]
            queries = [random.randint(1, 22) for _ in range(random.randint(1, 10))]
            self.assertEqual(solve(intervals, queries), brute(intervals, queries), (intervals, queries))

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, [[i, 10**7 - i] for i in range(1, n + 1)], list(range(n, 0, -1)))
        self.assertEqual(result[0], 10**7 - 2 * n + 1)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
