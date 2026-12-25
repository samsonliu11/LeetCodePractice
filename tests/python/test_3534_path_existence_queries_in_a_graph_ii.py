import unittest

from helpers import load_solution, rng, timed

module = load_solution("3534-path-existence-queries-in-a-graph-ii.py")
solve = module.Solution().pathExistenceQueries


def brute(n, nums, limit, queries):
    result = []
    for u, v in queries:
        layer, seen, steps = {u}, {u}, 0
        while layer and v not in layer:
            layer = {b for b in range(n) if b not in seen
                     and any(abs(nums[a] - nums[b]) <= limit for a in layer)}
            seen |= layer
            steps += 1
        result.append(steps if layer else -1)
    return result


class PathExistenceQueriesInAGraphIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(5, [1, 8, 3, 4, 2], 3, [[0, 3], [2, 4]]), [1, 1])
        self.assertEqual(solve(5, [5, 3, 1, 9, 10], 2, [[0, 1], [0, 2], [2, 3], [4, 3]]), [1, 2, -1, 1])
        self.assertEqual(solve(3, [3, 6, 1], 1, [[0, 0], [0, 1], [1, 2]]), [0, -1, -1])

    def test_random(self):
        random = rng()
        for _ in range(800):
            n = random.randint(1, 9)
            nums = [random.randint(0, 25) for _ in range(n)]
            limit = random.randint(0, 9)
            queries = [[random.randrange(n), random.randrange(n)] for _ in range(8)]
            self.assertEqual(solve(n, nums, limit, queries), brute(n, nums, limit, queries))

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, n, list(range(n)), 1, [[0, n - 1 - i] for i in range(n)])
        self.assertEqual(result, list(range(n - 1, -1, -1)))
        self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
