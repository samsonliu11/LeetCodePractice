import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("2242-maximum-score-of-a-node-sequence.py")
solve = module.Solution().maximumScore


def brute(scores, edges):
    linked = {tuple(e) for e in edges} | {tuple(e[::-1]) for e in edges}
    return max((sum(scores[v] for v in path) for path in permutations(range(len(scores)), 4)
                if all(step in linked for step in zip(path, path[1:]))), default=-1)


class MaximumScoreOfANodeSequenceTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(
            solve([5, 2, 9, 8, 4], [[0, 1], [1, 2], [2, 3], [0, 2], [1, 3], [2, 4]]),
            24,
        )
        self.assertEqual(solve([9, 20, 6, 4, 11, 12], [[0, 3], [5, 3], [2, 4], [1, 3]]), -1)

    def test_random(self):
        random = rng()
        for _ in range(700):
            n = random.randint(4, 7)
            pairs = [[u, v] for u in range(n) for v in range(u)]
            edges = random.sample(pairs, random.randint(0, min(len(pairs), 10)))
            scores = [random.randint(1, 9) for _ in range(n)]
            self.assertEqual(solve(scores, edges), brute(scores, edges))

    def test_large(self):
        n = 50000
        star = [[0, v] for v in range(1, n)]
        result, seconds = timed(solve, [10**8] * n, star)
        self.assertEqual(result, -1)
        self.assertLess(seconds, 2)
        self.assertEqual(solve([10**8] * n, star + [[1, 2]]), 4 * 10**8)


if __name__ == "__main__":
    unittest.main()
