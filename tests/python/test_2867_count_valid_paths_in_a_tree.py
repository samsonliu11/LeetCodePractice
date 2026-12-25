import unittest

from helpers import load_solution, rng, timed

module = load_solution("2867-count-valid-paths-in-a-tree.py")
solve = module.Solution().countPaths


PRIMES = {2, 3, 5, 7, 11, 13}


def brute(n, edges):
    links = {v: [] for v in range(1, n + 1)}
    for a, b in edges:
        links[a].append(b)
        links[b].append(a)
    found = 0
    for start in links:
        stack = [(start, 0, 0)]
        while stack:
            node, before, primes = stack.pop()
            primes += node in PRIMES
            found += node > start and primes == 1
            stack.extend((to, node, primes) for to in links[node] if to != before)
    return found


def random_tree(random, n, reach):
    names = random.sample(range(1, n + 1), n)
    return [[names[v], names[random.randint(max(0, v - reach), v - 1)]] for v in range(1, n)]


class CountValidPathsInATreeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(5, [[1, 2], [1, 3], [2, 4], [2, 5]]), 4)
        self.assertEqual(solve(6, [[1, 2], [1, 3], [2, 4], [3, 5], [3, 6]]), 6)

    def test_random(self):
        random = rng()
        self.assertEqual(solve(1, []), 0)
        for _ in range(1000):
            n = random.randint(1, 14)
            edges = random_tree(random, n, random.randint(1, 14))
            self.assertEqual(solve(n, edges), brute(n, edges))

    def test_large(self):
        n = 10**5
        # Around the prime center 2, the 90408 leaves that are not prime pair up freely.
        star = [[2, v] for v in range(1, n + 1) if v != 2]
        result, seconds = timed(solve, n, star)
        self.assertEqual(result, 90408 * 90407 // 2 + 90408)
        self.assertLess(seconds, 2)
        _, seconds = timed(solve, n, random_tree(rng(), n, 3))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
