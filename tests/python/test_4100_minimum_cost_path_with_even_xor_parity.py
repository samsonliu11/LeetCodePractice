import unittest

from helpers import load_solution, rng

module = load_solution("4100-minimum-cost-path-with-even-xor-parity.py")
solve = module.Solution().minActivationCost


class MinimumCostPathWithEvenXorParityTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1, 4], [0, 2, 6], [0, 3, 3], [3, 4, 5]], [3, 1, 7, 1, 3]), 7)
        self.assertEqual(solve([[0, 1, 5], [1, 2, 10]], [1, 7, 3]), 5)
        self.assertEqual(solve([[0, 1, 5], [0, 2, 7], [0, 3, 9]], [1, 3, 5, 9]), -1)

    def test_random(self):
        random = rng()
        missing = 0
        for _ in range(500):
            n = random.randint(2, 8)
            edges = [[random.randrange(v), v, random.randint(1, 9)] for v in range(1, n)]
            values = [random.randint(1, 8) for _ in range(n)]
            near = {u: [] for u in range(n)}
            for u, v, c in edges:
                near[u].append((v, c))
                near[v].append((u, c))
            expected = -1
            for start in range(n):
                todo = [(start, -1, values[start], 0)]
                while todo:
                    u, last, xor, cost = todo.pop()
                    if u != start and bin(xor).count("1") % 2 == 0 and (expected < 0 or cost < expected):
                        expected = cost
                    todo += [(v, u, xor ^ values[v], cost + c) for v, c in near[u] if v != last]
            missing += expected < 0
            self.assertEqual(solve(edges, values), expected)
        self.assertGreater(missing, 10)


if __name__ == "__main__":
    unittest.main()
