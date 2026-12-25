import unittest

from helpers import load_solution, rng, timed

module = load_solution("3123-find-edges-in-shortest-paths.py")
solve = module.Solution().findAnswer


def brute(n, edges):
    best, used = float("inf"), set()

    def walk(node, seen, length, path):
        nonlocal best, used
        if node == n - 1:
            if length < best:
                best, used = length, set()
            if length == best:
                used |= set(path)
            return
        for i, (a, b, w) in enumerate(edges):
            if node in (a, b) and a + b - node not in seen:
                walk(a + b - node, seen | {a + b - node}, length + w, path + [i])

    walk(0, {0}, 0, [])
    return [i in used for i in range(len(edges))]


class FindEdgesInShortestPathsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(6, [[0, 1, 4], [0, 2, 1], [1, 3, 2], [1, 4, 3], [1, 5, 1], [2, 3, 1], [3, 5, 3], [4, 5, 2]]), [True, True, True, False, True, True, True, False])
        self.assertEqual(solve(4, [[2, 0, 1], [0, 1, 1], [0, 3, 4], [3, 2, 2]]), [True, False, False, True])

    def test_random(self):
        random = rng()
        for _ in range(800):
            n = random.randint(2, 6)
            pairs = [(a, b) for a in range(n) for b in range(a)]
            edges = [[*pair, random.randint(1, 5)]
                     for pair in random.sample(pairs, random.randint(1, len(pairs)))]
            self.assertEqual(solve(n, edges), brute(n, edges), edges)

    def test_large(self):
        n = 50000
        result, seconds = timed(solve, n, [[v, v + 1, 1] for v in range(n - 1)])
        self.assertTrue(all(result))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
