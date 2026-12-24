import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("2493-divide-nodes-into-the-maximum-number-of-groups.py")
solve = module.Solution().magnificentSets


def brute(n, edges):
    best = -1
    for groups in product(range(n), repeat=n):
        if len(set(groups)) > best and set(groups) == set(range(max(groups) + 1)) \
                and all(abs(groups[a - 1] - groups[b - 1]) == 1 for a, b in edges):
            best = len(set(groups))
    return best


class DivideNodesIntoTheMaximumNumberOfGroupsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(6, [[1, 2], [1, 4], [1, 5], [2, 6], [2, 3], [4, 6]]), 4)
        self.assertEqual(solve(3, [[1, 2], [2, 3], [3, 1]]), -1)

    def test_random(self):
        random = rng()
        for round_ in range(200):
            n = random.randint(2, 5)
            pairs = [[a, b] for a in range(1, n + 1) for b in range(a + 1, n + 1)]
            if round_ % 2:
                pairs = [pair for pair in pairs if sum(pair) % 2]
            edges = random.sample(pairs, random.randint(1, len(pairs)))
            self.assertEqual(solve(n, edges), brute(n, edges), (n, edges))

    def test_large(self):
        path = [[i, i + 1] for i in range(1, 500)]
        dense = [[a, b] for a in range(1, 501, 2) for b in range(2, 501, 2)][:10000]
        for edges, expected in ((path, 500), (dense, None)):
            result, seconds = timed(solve, 500, edges)
            if expected:
                self.assertEqual(result, expected)
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
