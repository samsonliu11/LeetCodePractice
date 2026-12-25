import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("2973-find-number-of-coins-to-place-in-tree-nodes.py")
solve = module.Solution().placedCoins


def brute(edges, cost):
    n = len(cost)
    links = [[] for _ in range(n)]
    for a, b in edges:
        links[a].append(b)
        links[b].append(a)
    coins = [1] * n

    def collect(node, before):
        values = [cost[node]]
        for to in links[node]:
            if to != before:
                values += collect(to, node)
        if len(values) >= 3:
            coins[node] = max(0, max(a * b * c for a, b, c in combinations(values, 3)))
        return values

    collect(0, -1)
    return coins


def random_tree(random, n, reach):
    names = random.sample(range(n), n)
    return [[names[v], names[random.randint(max(0, v - reach), v - 1)]] for v in range(1, n)]


class FindNumberOfCoinsToPlaceInTreeNodesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(
            solve([[0, 1], [0, 2], [0, 3], [0, 4], [0, 5]], [1, 2, 3, 4, 5, 6]),
            [120, 1, 1, 1, 1, 1],
        )
        self.assertEqual(
            solve([[0, 1], [0, 2], [1, 3], [1, 4], [1, 5], [2, 6], [2, 7], [2, 8]], [1, 4, 2, 3, 5, 7, 8, -4, 2]),
            [280, 140, 32, 1, 1, 1, 1, 1, 1],
        )
        self.assertEqual(solve([[0, 1], [0, 2]], [1, 2, -2]), [0, 1, 1])

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(2, 10)
            edges = random_tree(random, n, random.randint(1, 10))
            lowest = random.choice((-10, -10, 1))
            highest = 10 if lowest > 0 else random.choice((-1, 10))
            cost = [random.randint(lowest, highest) or 1 for _ in range(n)]
            self.assertEqual(solve(edges, cost), brute(edges, cost))

    def test_large(self):
        random = rng()
        n = 2 * 10**4
        cost = [random.choice((-1, 1)) * random.randint(1, 10**4) for _ in range(n)]
        for reach in (1, 50, n):
            result, seconds = timed(solve, random_tree(random, n, reach), cost)
            self.assertEqual(len(result), n)
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
