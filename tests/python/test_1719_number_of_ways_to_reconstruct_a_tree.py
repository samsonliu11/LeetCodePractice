import unittest
from collections import Counter
from functools import cache
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("1719-number-of-ways-to-reconstruct-a-tree.py")
solve = module.Solution().checkWays


@cache
def relations(n):
    """Count, for every ancestor relation on 1..n, the rooted trees that produce it."""
    ways = Counter()
    for parents in product(range(n + 1), repeat=n):
        if parents.count(0) != 1:
            continue
        found, valid = set(), True
        for v in range(1, n + 1):
            u, steps = parents[v - 1], 0
            while u and steps <= n:
                found.add((min(u, v), max(u, v)))
                u, steps = parents[u - 1], steps + 1
            valid = valid and u == 0
        ways[frozenset(found)] += valid
    return ways


def brute(pairs):
    # Rename the values that occur to 1..n, keeping their order.
    names = {v: i for i, v in enumerate(sorted({v for pair in pairs for v in pair}), 1)}
    return min(2, relations(len(names))[frozenset((names[x], names[y]) for x, y in pairs)])


class NumberOfWaysToReconstructATreeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2], [2, 3]]), 1)
        self.assertEqual(solve([[1, 2], [2, 3], [1, 3]]), 2)
        self.assertEqual(solve([[1, 2], [2, 3], [2, 4], [1, 5]]), 0)

    def test_random(self):
        random = rng()
        outcomes = set()
        for _ in range(1500):
            n = random.randint(2, 6)
            parent = {v: random.randint(1, v - 1) for v in range(2, n + 1)}
            pairs = set()
            for v in range(2, n + 1):
                u = v
                while u in parent:
                    u = parent[u]
                    pairs.add((u, v))
            if random.random() < 0.4:
                pairs ^= {tuple(sorted(random.sample(range(1, n + 1), 2)))}
            if pairs:
                pairs = [list(pair) for pair in pairs]
                outcomes.add(brute(pairs))
                self.assertEqual(solve(pairs), brute(pairs), pairs)
        self.assertEqual(outcomes, {0, 1, 2})

    def test_large(self):
        result, seconds = timed(solve, [[x, y] for y in range(1, 448) for x in range(1, y)])
        self.assertEqual(result, 2)
        self.assertLess(seconds, 2)
        star = [[1, v] for v in range(2, 501)]
        self.assertEqual(solve(star), 1)


if __name__ == "__main__":
    unittest.main()
