import unittest

from helpers import load_solution, rng

module = load_solution("2646-minimize-the-total-price-of-the-trips.py")
solve = module.Solution().minimumTotalPrice


def brute(n, edges, price, trips):
    dist = [[0 if i == j else 99 for j in range(n)] for i in range(n)]
    for a, b in edges:
        dist[a][b] = dist[b][a] = 1
    for k in range(n):
        for i in range(n):
            for j in range(n):
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
    best = float("inf")
    for mask in range(1 << n):
        if any(mask >> a & 1 and mask >> b & 1 for a, b in edges):
            continue
        paid = [price[v] // (1 + (mask >> v & 1)) for v in range(n)]
        best = min(best, sum(paid[v] for a, b in trips for v in range(n)
                             if dist[a][v] + dist[v][b] == dist[a][b]))
    return best


class MinimizeTheTotalPriceOfTheTripsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(
            solve(4, [[0, 1], [1, 2], [1, 3]], [2, 2, 10, 6], [[0, 3], [2, 1], [2, 3]]),
            23,
        )
        self.assertEqual(solve(2, [[0, 1]], [2, 2], [[0, 0]]), 1)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 8)
            names = random.sample(range(n), n)
            edges = [[names[v], names[random.randrange(v)]] for v in range(1, n)]
            price = [2 * random.randint(1, 10) for _ in range(n)]
            trips = [[random.randrange(n), random.randrange(n)] for _ in range(random.randint(1, 5))]
            self.assertEqual(solve(n, edges, price, trips), brute(n, edges, price, trips))

    def test_large(self):
        path = [[i, i + 1] for i in range(49)]
        self.assertEqual(solve(50, path, [1000] * 50, [[0, 49]] * 100), 25 * 1500 * 100)


if __name__ == "__main__":
    unittest.main()
