import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("1976-number-of-ways-to-arrive-at-destination.py").Solution


def brute(n, roads):
    inf = float("inf")
    d = [[inf] * n for _ in range(n)]
    for i in range(n):
        d[i][i] = 0
    adj = [[] for _ in range(n)]
    for u, v, t in roads:
        d[u][v] = d[v][u] = t
        adj[u].append((v, t))
        adj[v].append((u, t))
    for k in range(n):
        for i in range(n):
            for j in range(n):
                if d[i][k] + d[k][j] < d[i][j]:
                    d[i][j] = d[i][k] + d[k][j]
    target = d[0][n - 1]

    def walk(u, spent):
        if u == n - 1:
            return 1
        return sum(walk(v, spent + t) for v, t in adj[u] if spent + t + d[v][n - 1] == target)

    return walk(0, 0) % (10**9 + 7)


def random_roads(r, n, maxw):
    roads = []
    used = set()
    for v in range(1, n):
        u = r.randrange(v)
        used.add((u, v))
        roads.append([u, v, r.randint(1, maxw)])
    for _ in range(r.randint(0, n * 2)):
        u, v = sorted(r.sample(range(n), 2)) if n > 1 else (0, 0)
        if u != v and (u, v) not in used:
            used.add((u, v))
            roads.append([v, u, r.randint(1, maxw)])
    return roads


class TestCountPaths(unittest.TestCase):
    def test_examples(self):
        roads = [[0, 6, 7], [0, 1, 2], [1, 2, 3], [1, 3, 3], [6, 3, 3], [3, 5, 1], [6, 5, 1], [2, 5, 1], [0, 4, 5], [4, 6, 2]]
        self.assertEqual(Solution().countPaths(7, roads), 4)
        self.assertEqual(Solution().countPaths(2, [[1, 0, 10]]), 1)

    def test_edge_cases(self):
        self.assertEqual(Solution().countPaths(1, []), 1)
        self.assertEqual(Solution().countPaths(3, [[0, 1, 1], [1, 2, 1], [0, 2, 2]]), 2)
        self.assertEqual(Solution().countPaths(3, [[0, 1, 10**9], [1, 2, 10**9], [0, 2, 10**9]]), 1)
        self.assertEqual(Solution().countPaths(4, [[0, 1, 1], [0, 2, 1], [1, 3, 1], [2, 3, 1], [1, 2, 1]]), 2)

    def test_random_against_brute(self):
        r = rng(1976)
        for _ in range(1500):
            n = r.randint(1, 8)
            roads = random_roads(r, n, r.choice((2, 5, 10**9)))
            self.assertEqual(Solution().countPaths(n, roads), brute(n, roads))

    def test_max_constraints(self):
        # Layers of 10 nodes fully joined with unit weights give 8 * 10^19 shortest paths.
        n = 200
        layers = [[0]] + [list(range(1 + 10 * i, 11 + 10 * i)) for i in range(19)] + [[191 + i for i in range(8)], [199]]
        roads = []
        for a, b in zip(layers, layers[1:]):
            roads += [[u, v, 1] for u in a for v in b]
        seen = {(min(u, v), max(u, v)) for u, v, _ in roads}
        for u in range(n):
            for v in range(u + 1, n):
                if (u, v) not in seen:
                    roads.append([u, v, 10**9])

        def workload():
            return [Solution().countPaths(n, roads) for _ in range(5)]

        out, seconds = timed(workload)
        self.assertEqual(out[0], 10**19 * 8 % (10**9 + 7))
        self.assertLess(seconds, 8.0)


if __name__ == "__main__":
    unittest.main()
