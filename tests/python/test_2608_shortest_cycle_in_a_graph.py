import unittest

from helpers import load_solution, rng, timed

module = load_solution("2608-shortest-cycle-in-a-graph.py")
solve = module.Solution().findShortestCycle


def brute(n, edges):
    best = n + 1
    for skip, (s, t) in enumerate(edges):
        distance = {s: 0}
        for _ in range(n):
            for i, (a, b) in enumerate(edges):
                if i != skip:
                    for x, y in ((a, b), (b, a)):
                        if x in distance:
                            distance[y] = min(distance.get(y, n), distance[x] + 1)
        best = min(best, distance.get(t, n) + 1)
    return best if best <= n else -1


class ShortestCycleInAGraphTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(7, [[0, 1], [1, 2], [2, 0], [3, 4], [4, 5], [5, 6], [6, 3]]), 3)
        self.assertEqual(solve(4, [[0, 1], [0, 2]]), -1)

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(2, 8)
            pairs = [[a, b] for a in range(n) for b in range(a)]
            edges = random.sample(pairs, random.randint(1, min(len(pairs), 11)))
            self.assertEqual(solve(n, edges), brute(n, edges), edges)

    def test_large(self):
        ring = [[v, (v + 1) % 1000] for v in range(1000)]
        result, seconds = timed(solve, 1000, ring)
        self.assertEqual(result, 1000)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
