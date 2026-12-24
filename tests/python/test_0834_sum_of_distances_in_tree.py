import unittest

from helpers import load_solution, rng, timed

module = load_solution("0834-sum-of-distances-in-tree.py")
solve = module.Solution().sumOfDistancesInTree


def brute(n, edges):
    distance = [[0 if i == j else n for j in range(n)] for i in range(n)]
    for a, b in edges:
        distance[a][b] = distance[b][a] = 1
    for k in range(n):
        for i in range(n):
            for j in range(n):
                distance[i][j] = min(distance[i][j], distance[i][k] + distance[k][j])
    return list(map(sum, distance))


class SumOfDistancesInTreeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(6, [[0, 1], [0, 2], [2, 3], [2, 4], [2, 5]]), [8, 12, 6, 10, 10, 10])
        self.assertEqual(solve(1, []), [0])
        self.assertEqual(solve(2, [[1, 0]]), [1, 1])

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(1, 10)
            label = random.sample(range(n), n)
            edges = [[label[i], label[random.randrange(i)]] for i in range(1, n)]
            self.assertEqual(solve(n, edges), brute(n, edges), edges)

    def test_large(self):
        n = 30000
        result, seconds = timed(solve, n, [[i, i + 1] for i in range(n - 1)])
        self.assertEqual(result, [i * (i + 1) // 2 + (n - 1 - i) * (n - i) // 2 for i in range(n)])
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
