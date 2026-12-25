import unittest

from helpers import load_solution, rng, timed

module = load_solution("3373-maximize-the-number-of-target-nodes-after-connecting-trees-ii.py")
solve = module.Solution().maxTargetNodes


def even_counts(n, edges):
    graph = [[] for _ in range(n)]
    for a, b in edges:
        graph[a].append(b)
        graph[b].append(a)
    counts = []
    for source in range(n):
        distance, queue = {source: 0}, [source]
        for u in queue:
            for v in graph[u]:
                if v not in distance:
                    distance[v] = distance[u] + 1
                    queue.append(v)
        counts.append(sum(d % 2 == 0 for d in distance.values()))
    return counts


def brute(edges1, edges2):
    n, m = len(edges1) + 1, len(edges2) + 1
    moved = [[a + n, b + n] for a, b in edges2]
    options = [even_counts(n + m, edges1 + moved + [[a, n + b]]) for a in range(n) for b in range(m)]
    return [max(option[i] for option in options) for i in range(n)]


class MaximizeTheNumberOfTargetNodesAfterConnectingTreesIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1], [0, 2], [2, 3], [2, 4]], [[0, 1], [0, 2], [0, 3], [2, 7], [1, 4], [4, 5], [4, 6]]), [8, 7, 7, 8, 8])
        self.assertEqual(solve([[0, 1], [0, 2], [0, 3], [0, 4]], [[0, 1], [1, 2], [2, 3]]), [3, 6, 6, 6, 6])

    def test_random(self):
        random = rng()
        for _ in range(300):
            trees = [[[v, random.randrange(v)] for v in range(1, random.randint(2, 6))] for _ in range(2)]
            self.assertEqual(solve(*trees), brute(*trees), trees)

    def test_large(self):
        path = [[v, v + 1] for v in range(99999)]
        result, seconds = timed(solve, path, path)
        self.assertEqual(result, [100000] * 100000)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
