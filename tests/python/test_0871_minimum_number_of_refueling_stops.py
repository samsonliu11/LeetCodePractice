import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

Solution = load_solution("0871-minimum-number-of-refueling-stops.py").Solution


def brute(target, start, stations):
    for k in range(len(stations) + 1):
        for chosen in combinations(range(len(stations)), k):
            fuel, pos, ok = start, 0, True
            for idx in chosen:
                p, f = stations[idx]
                fuel -= p - pos
                if fuel < 0:
                    ok = False
                    break
                pos, fuel = p, fuel + f
            if ok and fuel >= target - pos:
                return k
    return -1


class TestMinRefuelStops(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().minRefuelStops(1, 1, []), 0)
        self.assertEqual(Solution().minRefuelStops(100, 1, [[10, 100]]), -1)
        self.assertEqual(Solution().minRefuelStops(100, 10, [[10, 60], [20, 30], [30, 30], [60, 40]]), 2)

    def test_edge_cases(self):
        self.assertEqual(Solution().minRefuelStops(100, 50, [[50, 50]]), 1)
        self.assertEqual(Solution().minRefuelStops(100, 49, [[50, 50]]), -1)
        self.assertEqual(Solution().minRefuelStops(10**9, 10**9, [[1, 5]]), 0)
        self.assertEqual(Solution().minRefuelStops(100, 25, [[25, 25], [50, 25], [75, 25]]), 3)

    def test_random_against_brute(self):
        r = rng(871)
        for _ in range(2000):
            target = r.randint(2, 60)
            positions = sorted(r.sample(range(1, target), min(target - 1, r.randint(0, 8))))
            stations = [[p, r.randint(1, 25)] for p in positions]
            start = r.randint(1, 30)
            self.assertEqual(
                Solution().minRefuelStops(target, start, stations), brute(target, start, stations)
            )

    def test_max_constraints(self):
        r = rng(1)
        stations = [[i * 1000, r.randint(1, 1500)] for i in range(1, 501)]
        chain = [[i, 1] for i in range(1, 501)]

        def workload():
            out = []
            for _ in range(300):
                out.append(Solution().minRefuelStops(10**9, 1000, stations))
                out.append(Solution().minRefuelStops(501, 1, chain))
            return out

        out, seconds = timed(workload)
        self.assertEqual(out[1], 500)
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
