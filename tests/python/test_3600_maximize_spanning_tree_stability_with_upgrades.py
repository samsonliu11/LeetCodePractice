import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("3600-maximize-spanning-tree-stability-with-upgrades.py")
solve = module.Solution().maxStability


def brute(n, edges, k):
    best = -1
    for tree in combinations(edges, n - 1):
        if sum(e[3] for e in tree) != sum(e[3] for e in edges):
            continue
        reached = {0}
        for _ in range(n):
            for u, v, _s, _m in tree:
                if u in reached or v in reached:
                    reached |= {u, v}
        if len(reached) < n:
            continue
        free = [i for i, e in enumerate(tree) if not e[3]]
        for up in combinations(free, min(k, len(free))):
            best = max(best, min(e[2] * (2 if i in up else 1) for i, e in enumerate(tree)))
    return best


class MaximizeSpanningTreeStabilityWithUpgradesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, [[0, 1, 2, 1], [1, 2, 3, 0]], 1), 2)
        self.assertEqual(solve(3, [[0, 1, 4, 0], [1, 2, 3, 0], [0, 2, 1, 0]], 2), 6)
        self.assertEqual(solve(3, [[0, 1, 1, 1], [1, 2, 1, 1], [2, 0, 1, 1]], 0), -1)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(2, 5)
            pairs = [(a, b) for a in range(n) for b in range(a)]
            edges = [[*pair, random.randint(1, 12), int(random.random() < 0.2)]
                     for pair in random.sample(pairs, random.randint(1, len(pairs)))]
            k = random.randint(0, n)
            self.assertEqual(solve(n, edges, k), brute(n, edges, k), (edges, k))

    def test_large(self):
        n = 100000
        edges = [[v, v + 1, v + 1, 0] for v in range(n - 1)]
        result, seconds = timed(solve, n, edges, 10)
        self.assertEqual(result, 2)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
