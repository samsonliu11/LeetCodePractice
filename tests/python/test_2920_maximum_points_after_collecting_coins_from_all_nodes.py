import unittest

from helpers import load_solution, rng, timed

module = load_solution("2920-maximum-points-after-collecting-coins-from-all-nodes.py")
solve = module.Solution().maximumPoints


def brute(edges, coins, k):
    n = len(coins)
    graph = [[] for _ in range(n)]
    for a, b in edges:
        graph[a].append(b)
        graph[b].append(a)

    def best(v, parent, halved):
        pile = coins[v] >> halved
        return max(
            pile - k + sum(best(c, v, halved) for c in graph[v] if c != parent),
            pile // 2 + sum(best(c, v, halved + 1) for c in graph[v] if c != parent),
        )

    return best(0, -1, 0)


class MaximumPointsAfterCollectingCoinsFromAllNodesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1], [1, 2], [2, 3]], [10, 10, 3, 3], 5), 11)
        self.assertEqual(solve([[0, 1], [0, 2]], [8, 4, 4], 0), 16)

    def test_random(self):
        random = rng()
        for _ in range(800):
            n = random.randint(2, 9)
            edges = [random.sample([v, random.randrange(v)], 2) for v in range(1, n)]
            coins = [random.randint(0, 40) for _ in range(n)]
            k = random.randint(0, 15)
            self.assertEqual(solve(edges, coins, k), brute(edges, coins, k))

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, [[v, v + 1] for v in range(n - 1)], [10000] * n, 0)
        self.assertEqual(result, 10**9)
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
