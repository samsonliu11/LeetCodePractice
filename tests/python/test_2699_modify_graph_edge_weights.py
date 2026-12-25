import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("2699-modify-graph-edge-weights.py")
solve = module.Solution().modifiedGraphEdges


def shortest(n, edges, source, destination):
    dist = [float("inf")] * n
    dist[source] = 0
    for _ in range(n):
        for a, b, w in edges:
            dist[a], dist[b] = min(dist[a], dist[b] + w), min(dist[b], dist[a] + w)
    return dist[destination]


def feasible(n, edges, source, destination, target):
    choices = [range(1, target + 2) if w < 0 else (w,) for _, _, w in edges]
    return any(shortest(n, [(a, b, w) for (a, b, _), w in zip(edges, pick)], source, destination)
               == target for pick in product(*choices))


class ModifyGraphEdgeWeightsTest(unittest.TestCase):
    def check(self, n, edges, source, destination, target, possible):
        result = solve(n, edges, source, destination, target)
        self.assertEqual(bool(result), possible, (n, edges, source, destination, target))
        if result:
            self.assertEqual(len(result), len(edges))
            for (a, b, w), (x, y, z) in zip(edges, result):
                self.assertEqual({a, b}, {x, y})
                self.assertTrue(z == w or w == -1 and 1 <= z <= 2 * 10**9)
            self.assertEqual(shortest(n, result, source, destination), target)

    def test_examples(self):
        self.check(5, [[4, 1, -1], [2, 0, -1], [0, 3, -1], [4, 3, -1]], 0, 1, 5, True)
        self.check(3, [[0, 1, -1], [0, 2, 5]], 0, 2, 6, False)
        self.check(4, [[1, 0, 4], [1, 2, 3], [2, 3, 5], [0, 3, -1]], 0, 2, 6, True)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(2, 5)
            links = {(random.randrange(v), v) for v in range(1, n)}
            for _ in range(random.randint(0, 3)):
                links.add(tuple(sorted(random.sample(range(n), 2))))
            unknown = 4
            edges = []
            for a, b in links:
                hidden = unknown > 0 and random.random() < 0.5
                unknown -= hidden
                edges.append([a, b, -1 if hidden else random.randint(1, 5)])
            source, destination = random.sample(range(n), 2)
            target = random.randint(1, 5)
            self.check(n, edges, source, destination, target,
                       feasible(n, edges, source, destination, target))

    def test_large(self):
        random = rng()
        edges = [[a, b, random.choice((-1, 10**7))] for a in range(100) for b in range(a)]
        result, seconds = timed(solve, 100, edges, 0, 99, 10**7 - 5)
        self.assertEqual(shortest(100, result, 0, 99), 10**7 - 5)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
