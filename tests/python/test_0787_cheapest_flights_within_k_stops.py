import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0787-cheapest-flights-within-k-stops.py").Solution


def brute(n, flights, src, dst, k):
    adj = [[] for _ in range(n)]
    for u, v, w in flights:
        adj[u].append((v, w))
    best = [float("inf")]

    def dfs(u, spent, edges, visited):
        if u == dst:
            best[0] = min(best[0], spent)
            return
        if edges == k + 1:
            return
        for v, w in adj[u]:
            if v not in visited:
                visited.add(v)
                dfs(v, spent + w, edges + 1, visited)
                visited.remove(v)

    dfs(src, 0, 0, {src})
    return -1 if best[0] == float("inf") else best[0]


def random_flights(r, n, density):
    return [[u, v, r.randint(1, 20)] for u in range(n) for v in range(n) if u != v and r.random() < density]


class TestCheapestFlights(unittest.TestCase):
    def test_examples(self):
        flights = [[0, 1, 100], [1, 2, 100], [2, 0, 100], [1, 3, 600], [2, 3, 200]]
        self.assertEqual(Solution().findCheapestPrice(4, flights, 0, 3, 1), 700)
        tri = [[0, 1, 100], [1, 2, 100], [0, 2, 500]]
        self.assertEqual(Solution().findCheapestPrice(3, tri, 0, 2, 1), 200)
        self.assertEqual(Solution().findCheapestPrice(3, tri, 0, 2, 0), 500)

    def test_edge_cases(self):
        self.assertEqual(Solution().findCheapestPrice(2, [], 0, 1, 0), -1)
        self.assertEqual(Solution().findCheapestPrice(2, [[1, 0, 5]], 0, 1, 1), -1)
        self.assertEqual(Solution().findCheapestPrice(2, [[0, 1, 10000]], 0, 1, 0), 10000)
        chain = [[i, i + 1, 1] for i in range(4)] + [[0, 4, 100]]
        self.assertEqual(Solution().findCheapestPrice(5, chain, 0, 4, 2), 100)
        self.assertEqual(Solution().findCheapestPrice(5, chain, 0, 4, 3), 4)

    def test_random_against_brute(self):
        r = rng(787)
        for _ in range(1500):
            n = r.randint(2, 7)
            flights = random_flights(r, n, r.random())
            src, dst = r.sample(range(n), 2)
            k = r.randrange(n)
            self.assertEqual(Solution().findCheapestPrice(n, [f[:] for f in flights], src, dst, k),
                             brute(n, flights, src, dst, k))

    def test_max_constraints(self):
        r = rng(1)
        n = 100
        pairs = [(u, v) for u in range(n) for v in range(u + 1, n)]
        flights = [[u, v, r.randint(1, 10**4)] if r.random() < 0.5 else [v, u, r.randint(1, 10**4)]
                   for u, v in pairs]
        chain = [[i, i + 1, 1] for i in range(n - 1)]

        def workload():
            return (Solution().findCheapestPrice(n, flights, 0, 99, 99),
                    Solution().findCheapestPrice(n, chain, 0, 99, 99))

        (_, along_chain), seconds = timed(workload)
        self.assertEqual(along_chain, 99)
        self.assertLess(seconds, 10.0)


if __name__ == "__main__":
    unittest.main()
