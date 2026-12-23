import unittest

from helpers import load_solution, rng, timed

module = load_solution("1514-path-with-maximum-probability.py")
solve = module.Solution().maxProbability


def brute(n, edges, probabilities, start, end):
    best = [0.0] * n
    best[start] = 1.0
    for _ in range(n):
        for (a, b), p in zip(edges, probabilities):
            best[a], best[b] = max(best[a], best[b] * p), max(best[b], best[a] * p)
    return best[end]


class PathWithMaximumProbabilityTest(unittest.TestCase):
    def test_examples(self):
        edges = [[0, 1], [1, 2], [0, 2]]
        self.assertAlmostEqual(solve(3, edges, [0.5, 0.5, 0.2], 0, 2), 0.25)
        self.assertAlmostEqual(solve(3, edges, [0.5, 0.5, 0.3], 0, 2), 0.3)
        self.assertEqual(solve(3, [[0, 1]], [0.5], 0, 2), 0)
        self.assertEqual(solve(2, [[0, 1]], [0], 0, 1), 0)
        self.assertEqual(solve(2, [], [], 0, 1), 0)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            n = random.randint(2, 7)
            pairs = [[a, b] for a in range(n) for b in range(a + 1, n)]
            edges = random.sample(pairs, random.randint(0, len(pairs)))
            probabilities = [random.choice((0, 1, random.random())) for _ in edges]
            start, end = random.sample(range(n), 2)
            self.assertAlmostEqual(solve(n, edges, probabilities, start, end),
                                   brute(n, edges, probabilities, start, end), 9)

    def test_large(self):
        n = 10000
        edges = [[i, i + 1] for i in range(n - 1)] + [[i, i + 2] for i in range(n - 2)]
        result, seconds = timed(solve, n, edges, [1.0] * (n - 1) + [0.5] * (n - 2), 0, n - 1)
        self.assertEqual(result, 1.0)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
