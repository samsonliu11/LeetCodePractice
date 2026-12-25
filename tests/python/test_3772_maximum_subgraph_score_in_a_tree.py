import unittest

from helpers import load_solution, rng, timed

module = load_solution("3772-maximum-subgraph-score-in-a-tree.py")
solve = module.Solution().maxSubgraphScore


class MaximumSubgraphScoreInATreeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, [[0, 1], [1, 2]], [1, 0, 1]), [1, 1, 1])
        self.assertEqual(solve(5, [[1, 0], [1, 2], [1, 3], [3, 4]], [0, 1, 0, 1, 1]), [2, 3, 2, 3, 3])
        self.assertEqual(solve(2, [[0, 1]], [0, 0]), [-1, -1])

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(2, 9)
            edges = [random.sample([v, random.randrange(v)], 2) for v in range(1, n)]
            good = [random.randint(0, 1) for _ in range(n)]
            expected = [-n] * n
            for mask in range(1, 1 << n):
                nodes = [v for v in range(n) if mask >> v & 1]
                if sum(mask >> a & mask >> b & 1 for a, b in edges) == len(nodes) - 1:
                    score = sum(2 * good[v] - 1 for v in nodes)
                    for v in nodes:
                        expected[v] = max(expected[v], score)
            self.assertEqual(solve(n, edges, good), expected)

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, n, [[v, v + 1] for v in range(n - 1)], [1] * n)
        self.assertEqual(result, [n] * n)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
