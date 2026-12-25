import unittest

from helpers import load_solution, rng, timed

module = load_solution("2858-minimum-edge-reversals-so-every-node-is-reachable.py")
solve = module.Solution().minEdgeReversals


def brute(n, edges):
    result = []
    for root in range(n):
        seen, stack, flips = {root}, [root], 0
        while stack:
            node = stack.pop()
            for u, v in edges:
                if node in (u, v) and u + v - node not in seen:
                    flips += v == node
                    seen.add(u + v - node)
                    stack.append(u + v - node)
        result.append(flips)
    return result


class MinimumEdgeReversalsSoEveryNodeIsReachableTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(4, [[2, 0], [2, 1], [1, 3]]), [1, 1, 0, 2])
        self.assertEqual(solve(3, [[1, 2], [2, 0]]), [2, 0, 1])

    def test_random(self):
        random = rng()
        for _ in range(800):
            n = random.randint(2, 9)
            names = random.sample(range(n), n)
            edges = [random.sample([names[v], names[random.randrange(v)]], 2) for v in range(1, n)]
            self.assertEqual(solve(n, edges), brute(n, edges), edges)

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, n, [[v, v + 1] for v in range(n - 1)])
        self.assertEqual(result, list(range(n)))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
