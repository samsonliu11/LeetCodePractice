import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("1786-number-of-restricted-paths-from-first-to-last-node.py").Solution


def brute(n, edges):
    inf = float("inf")
    d = [[inf] * (n + 1) for _ in range(n + 1)]
    adj = [[] for _ in range(n + 1)]
    for i in range(n + 1):
        d[i][i] = 0
    for u, v, w in edges:
        d[u][v] = d[v][u] = min(d[u][v], w)
        adj[u].append(v)
        adj[v].append(u)
    for k in range(1, n + 1):
        for i in range(1, n + 1):
            for j in range(1, n + 1):
                d[i][j] = min(d[i][j], d[i][k] + d[k][j])
    count = 0

    def dfs(u, seen):
        nonlocal count
        if u == n:
            count += 1
            return
        for v in adj[u]:
            if v not in seen and d[v][n] < d[u][n]:
                dfs(v, seen | {v})

    dfs(1, {1})
    return count


class TestNumberOfRestrictedPaths(unittest.TestCase):
    def test_examples(self):
        e1 = [[1, 2, 3], [1, 3, 3], [2, 3, 1], [1, 4, 2], [5, 2, 2], [3, 5, 1], [5, 4, 10]]
        self.assertEqual(Solution().countRestrictedPaths(5, e1), 3)
        e2 = [[1, 3, 1], [4, 1, 2], [7, 3, 4], [2, 5, 3], [5, 6, 1], [6, 7, 2], [7, 5, 3], [2, 6, 4]]
        self.assertEqual(Solution().countRestrictedPaths(7, e2), 1)

    def test_edge_cases(self):
        self.assertEqual(Solution().countRestrictedPaths(1, []), 1)
        self.assertEqual(Solution().countRestrictedPaths(2, [[1, 2, 5]]), 1)
        self.assertEqual(Solution().countRestrictedPaths(3, [[1, 2, 1], [2, 3, 1], [1, 3, 2]]), 2)

    def test_random_against_brute(self):
        r = rng(1786)
        for _ in range(400):
            n = r.randint(2, 7)
            pairs = [(u, v) for u in range(1, n + 1) for v in range(u + 1, n + 1)]
            r.shuffle(pairs)
            edges = [[i, i + 1, r.randint(1, 5)] for i in range(1, n)]
            chosen = {(i, i + 1) for i in range(1, n)}
            for u, v in pairs[:r.randint(0, len(pairs))]:
                if (u, v) not in chosen:
                    edges.append([u, v, r.randint(1, 5)])
            self.assertEqual(Solution().countRestrictedPaths(n, edges), brute(n, edges), (n, edges))

    def test_max_constraints(self):
        r = rng(17860)
        n = 2 * 10 ** 4
        edges = [[i, i + 1, r.randint(1, 10 ** 5)] for i in range(1, n)]
        seen = {(i, i + 1) for i in range(1, n)}
        while len(edges) < 4 * 10 ** 4:
            u, v = sorted(r.sample(range(1, n + 1), 2))
            if (u, v) not in seen:
                seen.add((u, v))
                edges.append([u, v, r.randint(1, 10 ** 5)])
        out, seconds = timed(Solution().countRestrictedPaths, n, edges)
        self.assertGreaterEqual(out, 0)
        self.assertLess(seconds, 4.0)


if __name__ == "__main__":
    unittest.main()
