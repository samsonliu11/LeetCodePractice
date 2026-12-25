import unittest

from helpers import load_solution, rng, timed

module = load_solution("2045-second-minimum-time-to-reach-destination.py")
solve = module.Solution().secondMinimum


def brute(n, edges, time, change):
    """Simulate minute by minute: the set of possible arrival events, in time order."""
    graph = {v: set() for v in range(1, n + 1)}
    for u, v in edges:
        graph[u].add(v)
        graph[v].add(u)
    events, arrivals = {(0, 1)}, []
    while len(arrivals) < 2:
        now, u = min(events)
        events.discard((now, u))
        if u == n:
            arrivals.append(now)
        leave = now
        while leave // change % 2:
            leave += 1
        events |= {(leave + time, v) for v in graph[u]}
    return arrivals[1]


class SecondMinimumTimeToReachDestinationTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(5, [[1, 2], [1, 3], [1, 4], [3, 4], [4, 5]], 3, 5), 13)
        self.assertEqual(solve(2, [[1, 2]], 3, 2), 11)

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(2, 7)
            links = {(random.randint(1, v - 1), v) for v in range(2, n + 1)}
            for _ in range(random.randint(0, 4)):
                links.add(tuple(sorted(random.sample(range(1, n + 1), 2))))
            args = n, [list(e) for e in links], random.randint(1, 6), random.randint(1, 6)
            self.assertEqual(solve(*args), brute(*args), args)

    def test_large(self):
        n = 10**4
        result, seconds = timed(solve, n, [[i, i + 1] for i in range(1, n)], 1, 1000)
        self.assertGreater(result, n)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
