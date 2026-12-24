import unittest

from helpers import load_solution, rng, timed

module = load_solution("1627-graph-connectivity-with-threshold.py")
solve = module.Solution().areConnected


def brute(n, threshold):
    reach = [[any(x % z == 0 and y % z == 0 for z in range(threshold + 1, n + 1)) or x == y
              for y in range(1, n + 1)] for x in range(1, n + 1)]
    for k in range(n):
        for i in range(n):
            if reach[i][k]:
                reach[i] = [a or b for a, b in zip(reach[i], reach[k])]
    return reach


class GraphConnectivityWithThresholdTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(6, 2, [[1, 4], [2, 5], [3, 6]]), [False, False, True])
        self.assertEqual(solve(6, 0, [[4, 5], [3, 4], [3, 2], [2, 6], [1, 3]]), [True] * 5)
        self.assertEqual(solve(5, 1, [[4, 5], [4, 5], [3, 2], [2, 3], [3, 4]]), [False] * 5)

    def test_all_small(self):
        for n in range(2, 21):
            pairs = [[a, b] for a in range(1, n + 1) for b in range(1, n + 1) if a != b]
            for threshold in range(n + 1):
                reach = brute(n, threshold)
                self.assertEqual(solve(n, threshold, pairs), [reach[a - 1][b - 1] for a, b in pairs], (n, threshold))

    def test_large(self):
        random = rng()
        queries = [random.sample(range(1, 10001), 2) for _ in range(100000)]
        for threshold in (0, 1, 50, 10000):
            result, seconds = timed(solve, 10000, threshold, queries)
            self.assertLess(seconds, 2)
            self.assertEqual(all(result), threshold == 0)


if __name__ == "__main__":
    unittest.main()
