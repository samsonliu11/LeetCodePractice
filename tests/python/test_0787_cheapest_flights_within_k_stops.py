import unittest

from helpers import load_solution, rng, timed

module = load_solution("0787-cheapest-flights-within-k-stops.py")
solve = module.Solution().findCheapestPrice


def brute(n, flights, src, dst, k):
    best = -1
    pending = [(src, 0, 0)]
    while pending:
        city, cost, used = pending.pop()
        if city == dst and (best < 0 or cost < best):
            best = cost
        if used <= k:
            pending.extend((b, cost + price, used + 1) for a, b, price in flights if a == city)
    return best


class CheapestFlightsWithinKStopsTest(unittest.TestCase):
    def test_examples(self):
        flights = [[0, 1, 100], [1, 2, 100], [2, 0, 100], [1, 3, 600], [2, 3, 200]]
        self.assertEqual(solve(4, flights, 0, 3, 1), 700)
        triangle = [[0, 1, 100], [1, 2, 100], [0, 2, 500]]
        self.assertEqual(solve(3, triangle, 0, 2, 1), 200)
        self.assertEqual(solve(3, triangle, 0, 2, 0), 500)
        self.assertEqual(solve(2, [], 0, 1, 1), -1)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(2, 5)
            pairs = [(a, b) for a in range(n) for b in range(n) if a != b]
            chosen = random.sample(pairs, random.randint(0, n * (n - 1) // 2))
            flights = [[a, b, random.randint(1, 20)] for a, b in chosen]
            src, dst = random.sample(range(n), 2)
            k = random.randrange(n)
            self.assertEqual(solve(n, flights, src, dst, k), brute(n, flights, src, dst, k))

    def test_large(self):
        flights = [[a, b, 10000 if b > a + 1 else 1] for a in range(100) for b in range(a + 1, 100)]
        result, seconds = timed(solve, 100, flights, 0, 99, 99)
        self.assertEqual(result, 99)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
