import unittest

from helpers import load_solution, rng, timed

module = load_solution("3486-longest-special-path-ii.py")
solve = module.Solution().longestSpecialPath


class LongestSpecialPathIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1, 1], [1, 2, 3], [1, 3, 1], [2, 4, 6], [4, 7, 2], [3, 5, 2], [3, 6, 5], [6, 8, 3]], [1, 1, 0, 3, 1, 2, 1, 1, 0]), [9, 3])
        self.assertEqual(solve([[1, 0, 3], [0, 2, 4], [0, 3, 5]], [1, 1, 0, 2]), [5, 2])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(2, 12)
            nums = [random.randint(0, 5) for _ in range(n)]
            parent = [random.randint(max(0, v - 2), v - 1) if v else -1 for v in range(n)]
            up = [random.randint(1, 4) for _ in range(n)]
            best = (0, -1)
            for v in range(n):
                values, x, length = [nums[v]], v, 0
                while x and len(values) - len(set(values)) <= 1:
                    best = max(best, (length, -len(values)))
                    length += up[x]
                    x = parent[x]
                    values.append(nums[x])
                if len(values) - len(set(values)) <= 1:
                    best = max(best, (length, -len(values)))
            edges = [random.choice(([v, parent[v], up[v]], [parent[v], v, up[v]])) for v in range(1, n)]
            self.assertEqual(solve(edges, nums), [best[0], -best[1]], (edges, nums))

    def test_large(self):
        n = 50000
        result, seconds = timed(solve, [[v, v + 1, 1000] for v in range(n - 1)], list(range(n)))
        self.assertEqual(result, [(n - 1) * 1000, n])
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
