import unittest

from helpers import load_solution, rng, timed

module = load_solution("3977-minimum-time-to-reach-target-with-limited-power.py")
solve = module.Solution().minTimeMaxPower


def brute(n, edges, power, cost, source, target):
    found = []

    def walk(node, time, left):
        if node == target:
            found.append((time, -left))
        if left >= cost[node]:
            for u, v, t in edges:
                if u == node:
                    walk(v, time + t, left - cost[node])

    walk(source, 0, power)
    return [min(found)[0], -min(found)[1]] if found else [-1, -1]


class MinimumTimeToReachTargetWithLimitedPowerTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(5, [[0, 1, 1], [1, 4, 1], [0, 2, 1], [2, 3, 1], [3, 4, 1]], 4, [2, 3, 1, 1, 1], 0, 4), [3, 0])
        self.assertEqual(solve(3, [[0, 1, 2], [1, 2, 2], [2, 0, 2]], 3, [1, 1, 1], 1, 1), [0, 3])
        self.assertEqual(solve(4, [[0, 1, 3], [2, 3, 4]], 3, [1, 1, 1, 1], 0, 3), [-1, -1])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(1, 5)
            edges = [[random.randrange(n), random.randrange(n), random.randint(1, 6)]
                     for _ in range(random.randint(0, 8))]
            cost = [random.randint(1, 4) for _ in range(n)]
            args = n, edges, random.randint(1, 6), cost, random.randrange(n), random.randrange(n)
            self.assertEqual(solve(*args), brute(*args), args)

    def test_large(self):
        edges = [[v, (v + 1) % 999, 10**9] for v in range(999)] + [[998, 999, 1]]
        result, seconds = timed(solve, 1000, edges, 1000, [1] * 1000, 0, 999)
        self.assertEqual(result, [998 * 10**9 + 1, 1])
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
