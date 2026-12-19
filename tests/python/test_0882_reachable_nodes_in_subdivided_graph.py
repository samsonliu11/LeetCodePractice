import unittest
from collections import deque

from helpers import load_solution, rng, timed

Solution = load_solution("0882-reachable-nodes-in-subdivided-graph.py").Solution


def brute(edges, max_moves, n):
    adj = {i: [] for i in range(n)}
    nxt = n
    for u, v, cnt in edges:
        chain = [u] + list(range(nxt, nxt + cnt)) + [v]
        for node in range(nxt, nxt + cnt):
            adj[node] = []
        nxt += cnt
        for a, b in zip(chain, chain[1:]):
            adj[a].append(b)
            adj[b].append(a)
    dist = {0: 0}
    queue = deque([0])
    while queue:
        u = queue.popleft()
        if dist[u] == max_moves:
            continue
        for v in adj[u]:
            if v not in dist:
                dist[v] = dist[u] + 1
                queue.append(v)
    return len(dist)


class TestReachableNodes(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().reachableNodes([[0, 1, 10], [0, 2, 1], [1, 2, 2]], 6, 3), 13)
        self.assertEqual(Solution().reachableNodes([[0, 1, 4], [1, 2, 6], [0, 2, 8], [1, 3, 1]], 10, 4), 23)
        edges = [[1, 2, 4], [1, 4, 5], [1, 3, 1], [2, 3, 4], [3, 4, 5]]
        self.assertEqual(Solution().reachableNodes(edges, 17, 5), 1)

    def test_edge_cases(self):
        self.assertEqual(Solution().reachableNodes([], 0, 1), 1)
        self.assertEqual(Solution().reachableNodes([[0, 1, 5]], 0, 2), 1)
        self.assertEqual(Solution().reachableNodes([[0, 1, 0]], 1, 2), 2)
        self.assertEqual(Solution().reachableNodes([[0, 1, 5]], 3, 2), 4)
        self.assertEqual(Solution().reachableNodes([[0, 1, 10000]], 10**9, 2), 10002)

    def test_random_against_brute(self):
        r = rng(882)
        for _ in range(1000):
            n = r.randint(1, 7)
            pairs = [(u, v) for u in range(n) for v in range(u + 1, n) if r.random() < 0.5]
            edges = [[u, v, r.randint(0, 5)] for u, v in pairs]
            moves = r.randint(0, 15)
            self.assertEqual(Solution().reachableNodes(edges, moves, n), brute(edges, moves, n))

    def test_max_constraints(self):
        r = rng(1)
        n = 3000
        pairs = set()
        while len(pairs) < 10000:
            u, v = sorted(r.sample(range(n), 2))
            pairs.add((u, v))
        edges = [[u, v, r.randint(0, 10000)] for u, v in sorted(pairs)]

        def workload():
            return [Solution().reachableNodes(edges, m, n) for m in (10**9, 50000, 0)] * 5

        out, seconds = timed(workload)
        self.assertEqual(out[2], 1)
        self.assertLess(seconds, 6.0)


if __name__ == "__main__":
    unittest.main()
