import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("0847-shortest-path-visiting-all-nodes.py")
solve = module.Solution().shortestPathLength


def brute(graph):
    """Cheapest visiting order over all-pairs shortest distances."""
    n = len(graph)
    d = [[0 if i == j else 1 if j in graph[i] else n for j in range(n)] for i in range(n)]
    for m in range(n):
        for i in range(n):
            for j in range(n):
                d[i][j] = min(d[i][j], d[i][m] + d[m][j])
    return min(sum(d[a][b] for a, b in zip(order, order[1:])) for order in permutations(range(n)))


class ShortestPathVisitingAllNodesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2, 3], [0], [0], [0]]), 4)
        self.assertEqual(solve([[1], [0, 2, 4], [1, 3, 4], [2], [1, 2]]), 4)
        self.assertEqual(solve([[]]), 0)

    def test_random(self):
        random = rng()
        for _ in range(200):
            n = random.randint(1, 6)
            links = [set() for _ in range(n)]
            pairs = [(random.randrange(v), v) for v in range(1, n)]
            pairs += [tuple(random.sample(range(n), 2)) for _ in range(random.randint(0, 3)) if n > 1]
            for a, b in pairs:
                links[a].add(b)
                links[b].add(a)
            graph = [sorted(neighbors) for neighbors in links]
            self.assertEqual(solve(graph), brute(graph))

    def test_large(self):
        star = [list(range(1, 12))] + [[0]] * 11
        complete = [[b for b in range(12) if b != a] for a in range(12)]
        for graph, expected in ((star, 20), (complete, 11)):
            result, seconds = timed(solve, graph)
            self.assertEqual(result, expected)
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
