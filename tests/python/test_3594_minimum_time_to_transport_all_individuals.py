import unittest

from helpers import load_solution, rng, timed

module = load_solution("3594-minimum-time-to-transport-all-individuals.py")
solve = module.Solution().minTime


class MinimumTimeToTransportAllIndividualsTest(unittest.TestCase):
    def test_examples(self):
        self.assertAlmostEqual(solve(1, 1, 2, [5], [1.0, 1.3]), 5.0, places=5)
        self.assertAlmostEqual(solve(3, 2, 3, [2, 5, 8], [1.0, 1.5, 0.75]), 14.5, places=5)
        self.assertAlmostEqual(solve(2, 1, 2, [10, 10], [2.0, 2.0]), -1.0, places=5)

    def test_random(self):
        random = rng()
        for _ in range(150):
            n, k, m = random.randint(1, 4), random.randint(1, 3), random.randint(1, 3)
            time = [random.randint(1, 12) for _ in range(n)]
            mul = [random.randint(50, 200) / 100 for _ in range(m)]
            everyone, far = (1 << n) - 1, float("inf")
            cost = {(everyone, 0, 0): 0.0}
            changed = True
            while changed:
                changed = False
                for (base, side, stage), spent in list(cost.items()):
                    if not base:
                        continue
                    here = everyone ^ base if side else base
                    for group in range(1, everyone + 1):
                        if group & ~here or group.bit_count() > (1 if side else k):
                            continue
                        trip = max(time[i] for i in range(n) if group >> i & 1) * mul[stage]
                        state = base ^ group, 1 - side, (stage + int(trip)) % m
                        if spent + trip < cost.get(state, far) - 1e-12:
                            cost[state] = spent + trip
                            changed = True
            expected = min((v for (base, _, _), v in cost.items() if not base), default=-1.0)
            self.assertAlmostEqual(solve(n, k, m, time, mul), expected, places=6)

    def test_large(self):
        _, seconds = timed(solve, 12, 5, 5, [100 - 7 * i for i in range(12)], [0.5, 1.37, 2.0, 0.93, 1.71])
        self.assertLess(seconds, 10)


if __name__ == "__main__":
    unittest.main()
