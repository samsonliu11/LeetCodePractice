import unittest

from helpers import load_solution, rng, timed

module = load_solution("3887-incremental-even-weighted-cycle-queries.py")
solve = module.Solution().numberOfEdgesAdded


def brute(n, edges):
    kept = []
    for edge in edges:
        trial, potential, good = kept + [edge], {}, True
        for start in range(n):
            if start in potential:
                continue
            potential[start], stack = 0, [start]
            while stack:
                a = stack.pop()
                for u, v, w in trial:
                    if a in (u, v):
                        b = u + v - a
                        if b not in potential:
                            potential[b] = potential[a] ^ w
                            stack.append(b)
                        good &= potential[b] == potential[a] ^ w
        if good:
            kept = trial
    return len(kept)


class IncrementalEvenWeightedCycleQueriesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, [[0, 1, 1], [1, 2, 1], [0, 2, 1]]), 2)
        self.assertEqual(solve(3, [[0, 1, 1], [1, 2, 1], [0, 2, 0]]), 3)

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(3, 7)
            pairs = [(a, b) for b in range(n) for a in range(b)]
            edges = [[*pair, random.randint(0, 1)]
                     for pair in random.sample(pairs, random.randint(1, len(pairs)))]
            self.assertEqual(solve(n, edges), brute(n, edges), edges)

    def test_large(self):
        n = 50000
        result, seconds = timed(solve, n, [[v, v + 1, v % 2] for v in range(n - 1)] + [[0, n - 1, 1]])
        self.assertEqual(result, n)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
