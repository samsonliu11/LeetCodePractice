import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("2203-minimum-weighted-subgraph-with-the-required-paths.py").Solution


def brute(n, edges, s1, s2, dest):
    best = -1
    m = len(edges)
    for mask in range(1 << m):
        adj = [[] for _ in range(n)]
        weight = 0
        for i in range(m):
            if mask >> i & 1:
                u, v, w = edges[i]
                adj[u].append(v)
                weight += w
        if best != -1 and weight >= best:
            continue

        def reaches(src):
            seen, stack = {src}, [src]
            while stack:
                u = stack.pop()
                for v in adj[u]:
                    if v not in seen:
                        seen.add(v)
                        stack.append(v)
            return dest in seen

        if reaches(s1) and reaches(s2):
            best = weight
    return best


class TestMinimumWeightedSubgraph(unittest.TestCase):
    def test_examples(self):
        edges = [[0, 2, 2], [0, 5, 6], [1, 0, 3], [1, 4, 5], [2, 1, 1], [2, 3, 3], [2, 3, 4], [3, 4, 2], [4, 5, 1]]
        self.assertEqual(Solution().minimumWeight(6, edges, 0, 1, 5), 9)
        self.assertEqual(Solution().minimumWeight(3, [[0, 1, 1], [2, 1, 1]], 0, 1, 2), -1)

    def test_edge_cases(self):
        self.assertEqual(Solution().minimumWeight(3, [], 0, 1, 2), -1)
        self.assertEqual(Solution().minimumWeight(3, [[0, 2, 4], [1, 2, 5]], 0, 1, 2), 9)
        self.assertEqual(Solution().minimumWeight(3, [[0, 1, 1], [1, 2, 1]], 0, 1, 2), 2)
        self.assertEqual(Solution().minimumWeight(4, [[0, 3, 1], [1, 3, 1], [0, 1, 1]], 0, 1, 3), 2)

    def test_random_against_brute(self):
        r = rng(2203)
        for _ in range(400):
            n = r.randint(3, 5)
            edges = []
            for _ in range(r.randint(0, 8)):
                u, v = r.sample(range(n), 2)
                edges.append([u, v, r.randint(1, 6)])
            s1, s2, dest = r.sample(range(n), 3)
            self.assertEqual(Solution().minimumWeight(n, edges, s1, s2, dest), brute(n, edges, s1, s2, dest),
                             (n, edges, s1, s2, dest))

    def test_max_constraints(self):
        r = rng(22030)
        n = 10 ** 5
        edges = [[i, i + 1, r.randint(1, 10 ** 5)] for i in range(n - 1)]
        while len(edges) < 10 ** 5:
            u, v = r.randrange(n), r.randrange(n)
            if u != v:
                edges.append([u, v, r.randint(1, 10 ** 5)])
        out, seconds = timed(Solution().minimumWeight, n, edges, 0, 1, n - 1)
        self.assertGreater(out, 0)
        self.assertLess(seconds, 6.0)


if __name__ == "__main__":
    unittest.main()
