import unittest
from itertools import combinations
from math import floor

from helpers import load_solution, rng, timed

Solution = load_solution("3594-minimum-time-to-transport-all-individuals.py").Solution


def brute(n, k, m, time, mul):
    # Bellman-Ford relaxation over (camp set, stage, boat side) until nothing improves.
    inf = float("inf")
    full = (1 << n) - 1
    dist = {(full, 0, 1): 0.0}
    changed = True
    while changed:
        changed = False
        for (camp, stage, side), d in list(dist.items()):
            moves = []
            if camp == 0:
                continue
            if side == 1:
                here = [i for i in range(n) if camp >> i & 1]
                for size in range(1, min(k, len(here)) + 1):
                    for group in combinations(here, size):
                        cost = max(time[i] for i in group) * mul[stage]
                        mask = sum(1 << i for i in group)
                        moves.append(((camp ^ mask, (stage + floor(cost)) % m, 0), cost))
            else:
                for r in range(n):
                    if not camp >> r & 1:
                        cost = time[r] * mul[stage]
                        moves.append(((camp | 1 << r, (stage + floor(cost)) % m, 1), cost))
            for state, cost in moves:
                if d + cost < dist.get(state, inf) - 1e-9:
                    dist[state] = d + cost
                    changed = True
    best = min((d for (camp, _, _), d in dist.items() if camp == 0), default=inf)
    return -1.0 if best == inf else best


class TestMinimumTimeToTransport(unittest.TestCase):
    def test_examples(self):
        self.assertAlmostEqual(Solution().minTime(1, 1, 2, [5], [1.0, 1.3]), 5.0)
        self.assertAlmostEqual(Solution().minTime(3, 2, 3, [2, 5, 8], [1.0, 1.5, 0.75]), 14.5)
        self.assertAlmostEqual(Solution().minTime(2, 1, 2, [10, 10], [2.0, 2.0]), -1.0)

    def test_edge_cases(self):
        self.assertAlmostEqual(Solution().minTime(1, 5, 5, [100], [2.0, 1, 1, 1, 1]), 200.0)
        self.assertAlmostEqual(Solution().minTime(5, 5, 1, [1, 2, 3, 4, 5], [0.5]), 2.5)
        self.assertAlmostEqual(Solution().minTime(12, 1, 3, [1] * 12, [1.0, 1.0, 1.0]), -1.0)
        self.assertAlmostEqual(Solution().minTime(2, 2, 1, [7, 3], [1.0]), 7.0)

    def test_random_against_brute(self):
        r = rng(3594)
        for _ in range(250):
            n = r.randint(1, 5)
            k = r.randint(1, 5)
            m = r.randint(1, 5)
            time = [r.randint(1, 100) for _ in range(n)]
            mul = [r.randint(50, 200) / 100 for _ in range(m)]
            got = Solution().minTime(n, k, m, time, mul)
            self.assertAlmostEqual(got, brute(n, k, m, time, mul), places=6, msg=(n, k, m, time, mul))

    def test_max_constraints(self):
        r = rng(1)
        time = [r.randint(1, 100) for _ in range(12)]
        mul = [r.randint(50, 200) / 100 for _ in range(5)]

        def workload():
            return Solution().minTime(12, 5, 5, time, mul), Solution().minTime(12, 2, 5, time, mul)

        (a, b), seconds = timed(workload)
        self.assertGreater(a, 0)
        self.assertGreaterEqual(b, a - 1e-9)
        self.assertLess(seconds, 30.0)


if __name__ == "__main__":
    unittest.main()
