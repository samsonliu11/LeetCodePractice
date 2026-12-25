import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("3530-maximum-profit-from-valid-topological-order-in-dag.py")
solve = module.Solution().maxProfit


class MaximumProfitFromValidTopologicalOrderInDagTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2, [[0, 1]], [2, 3]), 8)
        self.assertEqual(solve(3, [[0, 1], [0, 2]], [1, 6, 3]), 25)

    def test_random(self):
        random = rng()
        for _ in range(250):
            n = random.randint(1, 6)
            names = random.sample(range(n), n)
            edges = [[names[i], names[j]] for i in range(n) for j in range(i + 1, n) if random.random() < 0.3]
            score = [random.randint(1, 6) for _ in range(n)]
            best = 0
            for order in permutations(range(n)):
                place = {v: i for i, v in enumerate(order, 1)}
                if all(place[u] < place[v] for u, v in edges):
                    best = max(best, sum(score[v] * place[v] for v in order))
            self.assertEqual(solve(n, edges, score), best)

    def test_large(self):
        random = rng()
        pairs = [[i, i + 11] for i in range(11)]
        chain = [[i, i + 2] for i in range(20)]
        sparse = [[i, j] for i in range(22) for j in range(i + 1, 22) if random.random() < 0.06]
        for edges in ([], pairs, chain, sparse):
            _, seconds = timed(solve, 22, edges, [random.randint(1, 10**5) for _ in range(22)])
            self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
