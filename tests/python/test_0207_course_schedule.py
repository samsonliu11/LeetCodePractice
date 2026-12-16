import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0207-course-schedule.py").Solution


def has_cycle(n, prerequisites):
    """Reference: three-color DFS over edges prerequisite -> course."""
    graph = [[] for _ in range(n)]
    for course, prerequisite in prerequisites:
        graph[prerequisite].append(course)
    color = [0] * n

    def visit(node):
        color[node] = 1
        for nxt in graph[node]:
            if color[nxt] == 1 or (color[nxt] == 0 and visit(nxt)):
                return True
        color[node] = 2
        return False

    return any(color[v] == 0 and visit(v) for v in range(n))


class TestCanFinish(unittest.TestCase):
    def test_examples(self):
        self.assertTrue(Solution().canFinish(2, [[1, 0]]))
        self.assertFalse(Solution().canFinish(2, [[1, 0], [0, 1]]))

    def test_edge_cases(self):
        self.assertTrue(Solution().canFinish(1, []))
        self.assertFalse(Solution().canFinish(1, [[0, 0]]))
        self.assertTrue(Solution().canFinish(3, [[1, 0], [2, 0], [2, 1]]))
        self.assertFalse(Solution().canFinish(3, [[1, 0], [2, 1], [0, 2]]))
        self.assertFalse(Solution().canFinish(4, [[1, 0], [3, 2], [2, 3]]))

    def test_random_against_reference(self):
        r = rng(207)
        for _ in range(3000):
            n = r.randint(1, 8)
            pairs = [[a, b] for a in range(n) for b in range(n) if a != b or r.random() < 0.05]
            prerequisites = r.sample(pairs, r.randint(0, min(len(pairs), 12)))
            self.assertEqual(Solution().canFinish(n, prerequisites), not has_cycle(n, prerequisites),
                             (n, prerequisites))

    def test_max_constraints(self):
        n = 2000
        chain = [[i + 1, i] for i in range(n - 1)]
        dense = [[a, b] for a in range(n) for b in range(a - 1)][: 5000 - len(chain)]
        dag = chain + dense
        result, seconds = timed(Solution().canFinish, n, dag)
        self.assertTrue(result)
        self.assertLess(seconds, 2.0)
        self.assertFalse(Solution().canFinish(n, chain + [[0, n - 1]]))


if __name__ == "__main__":
    unittest.main()
