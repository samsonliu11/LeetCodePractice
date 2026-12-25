import unittest

from helpers import load_solution, rng, timed

module = load_solution("3615-longest-palindromic-path-in-graph.py")
solve = module.Solution().maxLen


class LongestPalindromicPathInGraphTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, [[0, 1], [1, 2]], 'aba'), 3)
        self.assertEqual(solve(3, [[0, 1], [0, 2]], 'abc'), 1)
        self.assertEqual(solve(4, [[0, 2], [0, 3], [3, 1]], 'bbac'), 3)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(1, 7)
            pairs = [[i, j] for i in range(n) for j in range(i + 1, n)]
            edges = random.sample(pairs, random.randint(min(n - 1, len(pairs)), len(pairs)))
            label = "".join(random.choices("ab", k=n))
            near = [[] for _ in range(n)]
            for u, v in edges:
                near[u].append(v)
                near[v].append(u)

            def longest(path):
                word = [label[v] for v in path]
                return max([len(path) if word == word[::-1] else 0] +
                           [longest(path + [w]) for w in near[path[-1]] if w not in path])

            self.assertEqual(solve(n, edges, label), max(longest([v]) for v in range(n)))

    def test_large(self):
        # One isolated node keeps the length bound out of reach.
        edges = [[i, j] for i in range(13) for j in range(i + 1, 13)]
        result, seconds = timed(solve, 14, edges, "a" * 14)
        self.assertEqual(result, 13)
        self.assertLess(seconds, 8)


if __name__ == "__main__":
    unittest.main()
