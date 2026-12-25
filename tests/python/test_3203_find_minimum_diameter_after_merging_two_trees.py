import unittest

from helpers import load_solution, rng, timed

module = load_solution("3203-find-minimum-diameter-after-merging-two-trees.py")
solve = module.Solution().minimumDiameterAfterMerge


def longest(n, edges):
    distance = [[0 if a == b else 999 for b in range(n)] for a in range(n)]
    for a, b in edges:
        distance[a][b] = distance[b][a] = 1
    for m in range(n):
        for a in range(n):
            for b in range(n):
                distance[a][b] = min(distance[a][b], distance[a][m] + distance[m][b])
    return max(map(max, distance))


def brute(edges1, edges2):
    n, m = len(edges1) + 1, len(edges2) + 1
    moved = [[a + n, b + n] for a, b in edges2]
    return min(longest(n + m, edges1 + moved + [[a, n + b]]) for a in range(n) for b in range(m))


class FindMinimumDiameterAfterMergingTwoTreesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1], [0, 2], [0, 3]], [[0, 1]]), 3)
        self.assertEqual(solve([[0, 1], [0, 2], [0, 3], [2, 4], [2, 5], [3, 6], [2, 7]], [[0, 1], [0, 2], [0, 3], [2, 4], [2, 5], [3, 6], [2, 7]]), 5)

    def test_random(self):
        random = rng()
        for _ in range(150):
            trees = [[[v, random.randint(max(0, v - 2), v - 1)] for v in range(1, random.randint(1, 6))]
                     for _ in range(2)]
            self.assertEqual(solve(*trees), brute(*trees), trees)

    def test_large(self):
        path = [[v, v + 1] for v in range(99999)]
        result, seconds = timed(solve, path, path)
        self.assertEqual(result, 100001)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
