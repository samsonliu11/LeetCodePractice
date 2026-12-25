import unittest

from helpers import load_solution, rng, timed

module = load_solution("2581-count-number-of-possible-root-nodes.py")
solve = module.Solution().rootCount


def brute(edges, guesses, k):
    n, count = len(edges) + 1, 0
    for root in range(n):
        parent, stack = {root: None}, [root]
        while stack:
            u = stack.pop()
            for a, b in edges:
                if u in (a, b) and a + b - u not in parent:
                    parent[a + b - u] = u
                    stack.append(a + b - u)
        count += sum(parent[v] == u for u, v in guesses) >= k
    return count


class CountNumberOfPossibleRootNodesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1], [1, 2], [1, 3], [4, 2]], [[1, 3], [0, 1], [1, 0], [2, 4]], 3), 3)
        self.assertEqual(solve([[0, 1], [1, 2], [2, 3], [3, 4]], [[1, 0], [3, 4], [2, 1], [3, 2]], 1), 5)

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(2, 9)
            edges = [random.sample([v, random.randrange(v)], 2) for v in range(1, n)]
            both = edges + [[b, a] for a, b in edges]
            guesses = random.sample(both, random.randint(1, len(both)))
            k = random.randint(0, len(guesses))
            self.assertEqual(solve(edges, guesses, k), brute(edges, guesses, k))

    def test_large(self):
        edges = [[v, v + 1] for v in range(99999)]
        result, seconds = timed(solve, edges, edges, 50000)
        self.assertEqual(result, 50000)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
