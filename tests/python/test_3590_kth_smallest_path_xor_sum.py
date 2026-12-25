import unittest

from helpers import load_solution, rng, timed

module = load_solution("3590-kth-smallest-path-xor-sum.py")
solve = module.Solution().kthSmallest


class KthSmallestPathXorSumTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([-1, 0, 0], [1, 1, 1], [[0, 1], [0, 2], [0, 3]]), [0, 1, -1])
        self.assertEqual(solve([-1, 0, 1], [5, 2, 7], [[0, 1], [1, 2], [1, 3], [2, 1]]), [0, 7, -1, 0])

    def test_random(self):
        random = rng()
        for _ in range(800):
            n = random.randint(1, 14)
            names = [0] + random.sample(range(1, n), n - 1)
            par = [-1] * n
            for v in range(1, n):
                par[names[v]] = names[random.randint(max(0, v - 3), v - 1)]
            vals = [random.randint(0, 15) for _ in range(n)]
            queries, expected = [], []
            for u in range(n):
                found = set()
                for v in range(n):
                    x, total, inside = v, 0, False
                    while x >= 0:
                        inside |= x == u
                        total ^= vals[x]
                        x = par[x]
                    if inside:
                        found.add(total)
                for k in range(1, n + 1):
                    queries.append([u, k])
                    expected.append(sorted(found)[k - 1] if k <= len(found) else -1)
            self.assertEqual(solve(par, vals, queries), expected)

    def test_large(self):
        random, n = rng(1), 50000
        vals = [random.randint(0, 100000) for _ in range(n)]
        for par in (list(range(-1, n - 1)), [-1] + [(v - 1) // 2 for v in range(1, n)]):
            _, seconds = timed(solve, par, vals, [[random.randrange(n), 5] for _ in range(n)])
            self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
