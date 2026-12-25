import unittest

from helpers import load_solution, rng, timed

module = load_solution("0815-bus-routes.py")
solve = module.Solution().numBusesToDestination


def brute(routes, source, target):
    reachable = {source}
    for buses in range(len(routes) + 1):
        if target in reachable:
            return buses
        reachable |= {stop for route in routes if reachable & set(route) for stop in route}
    return -1


class BusRoutesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2, 7], [3, 6, 7]], 1, 6), 2)
        self.assertEqual(solve([[7, 12], [4, 5, 15], [6], [15, 19], [9, 12, 13]], 15, 12), -1)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            stops = random.randint(1, 12)
            routes = [random.sample(range(stops), random.randint(1, min(4, stops)))
                      for _ in range(random.randint(1, 7))]
            source, target = random.randrange(stops + 1), random.randrange(stops + 1)
            self.assertEqual(solve(routes, source, target), brute(routes, source, target))

    def test_large(self):
        chain = [list(range(i * 199, i * 199 + 200)) for i in range(500)]
        result, seconds = timed(solve, chain, 0, 500 * 199)
        self.assertEqual(result, 500)
        self.assertLess(seconds, 2)
        shared = [[0] + list(range(i * 199 + 1, i * 199 + 200)) for i in range(500)]
        self.assertEqual(solve(shared, 1, 500 * 199), 2)


if __name__ == "__main__":
    unittest.main()
