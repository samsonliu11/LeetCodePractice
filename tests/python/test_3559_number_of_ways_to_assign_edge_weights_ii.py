import unittest

from helpers import load_solution, rng, timed

module = load_solution("3559-number-of-ways-to-assign-edge-weights-ii.py")
solve = module.Solution().assignEdgeWeights


class NumberOfWaysToAssignEdgeWeightsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2]], [[1, 1], [1, 2]]), [0, 1])
        self.assertEqual(solve([[1, 2], [1, 3], [3, 4], [3, 5]], [[1, 4], [3, 4], [2, 5]]), [2, 1, 4])

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(2, 11)
            names = [1] + random.sample(range(2, n + 1), n - 1)
            parent = {names[v]: names[random.randint(max(0, v - 3), v - 1)] for v in range(1, n)}
            edges = [random.sample(pair, 2) for pair in parent.items()]
            queries, expected = [], []
            for u in range(1, n + 1):
                for v in range(1, n + 1):
                    lines = []
                    for x in (u, v):
                        line = {x}
                        while x in parent:
                            x = parent[x]
                            line.add(x)
                        lines.append(line)
                    length = len(lines[0] ^ lines[1])
                    queries.append([u, v])
                    expected.append(sum(mask.bit_count() % 2 for mask in range(1 << length)))
            self.assertEqual(solve(edges, queries), expected)

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, [[v, v + 1] for v in range(1, n)], [[1, n]] * n)
        self.assertEqual(result, [pow(2, n - 2, 10**9 + 7)] * n)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
