import unittest

from helpers import load_solution, rng, timed

module = load_solution("3924-minimum-threshold-path-with-limited-heavy-edges.py")
solve = module.Solution().minimumThreshold


def brute(n, edges, source, target, k):
    for threshold in range(max([0] + [w for _, _, w in edges]) + 1):
        heavy = [n + 99] * n
        heavy[source] = 0
        for _ in range(n):
            for u, v, w in edges:
                heavy[v] = min(heavy[v], heavy[u] + (w > threshold))
                heavy[u] = min(heavy[u], heavy[v] + (w > threshold))
        if heavy[target] <= k:
            return threshold
    return -1


class MinimumThresholdPathWithLimitedHeavyEdgesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(6, [[0, 1, 5], [1, 2, 3], [3, 4, 4], [4, 5, 1], [1, 4, 2]], 0, 3, 1), 4)
        self.assertEqual(solve(6, [[0, 1, 3], [1, 2, 4], [3, 4, 5], [4, 5, 6]], 0, 4, 1), -1)
        self.assertEqual(solve(4, [[0, 1, 2], [1, 2, 2], [2, 3, 2], [3, 0, 2]], 0, 0, 0), 0)

    def test_random(self):
        random = rng()
        for _ in range(1200):
            n = random.randint(1, 7)
            edges = [[random.randrange(n), random.randrange(n), random.randint(1, 9)]
                     for _ in range(random.randint(0, 10))]
            args = n, edges, random.randrange(n), random.randrange(n), random.randint(0, min(3, len(edges)))
            self.assertEqual(solve(*args), brute(*args), args)

    def test_large(self):
        edges = [[v, v + 1, 10**9 - v] for v in range(999)]
        result, seconds = timed(solve, 1000, edges, 0, 999, 500)
        self.assertEqual(result, 10**9 - 500)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
