import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("1494-parallel-courses-ii.py").Solution


def brute(n, relations, k):
    prereq = [0] * n
    for a, b in relations:
        prereq[b - 1] |= 1 << (a - 1)
    full = (1 << n) - 1
    dist = {0: 0}
    queue = [0]
    for mask in queue:
        if mask == full:
            return dist[mask]
        avail = 0
        for i in range(n):
            if not mask >> i & 1 and prereq[i] & mask == prereq[i]:
                avail |= 1 << i
        sub = avail
        while sub:
            if bin(sub).count("1") <= k and mask | sub not in dist:
                dist[mask | sub] = dist[mask] + 1
                queue.append(mask | sub)
            sub = (sub - 1) & avail
    return -1


def random_dag(r, n):
    order = list(range(1, n + 1))
    r.shuffle(order)
    p = r.random()
    return [[order[i], order[j]] for i in range(n) for j in range(i + 1, n) if r.random() < p * 0.5]


class TestParallelCoursesII(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().minNumberOfSemesters(4, [[2, 1], [3, 1], [1, 4]], 2), 3)
        self.assertEqual(Solution().minNumberOfSemesters(5, [[2, 1], [3, 1], [4, 1], [1, 5]], 2), 4)

    def test_edge_cases(self):
        self.assertEqual(Solution().minNumberOfSemesters(1, [], 1), 1)
        self.assertEqual(Solution().minNumberOfSemesters(15, [], 15), 1)
        self.assertEqual(Solution().minNumberOfSemesters(15, [], 4), 4)
        chain = [[i, i + 1] for i in range(1, 15)]
        self.assertEqual(Solution().minNumberOfSemesters(15, chain, 15), 15)
        self.assertEqual(Solution().minNumberOfSemesters(12, [[1, 2], [3, 4], [5, 6], [7, 8]], 2), 6)

    def test_random_against_brute(self):
        r = rng(1494)
        for _ in range(1500):
            n = r.randint(1, 8)
            rel = random_dag(r, n)
            k = r.randint(1, n)
            self.assertEqual(Solution().minNumberOfSemesters(n, rel, k), brute(n, rel, k), (n, rel, k))

    def test_max_constraints(self):
        r = rng(1)
        cases = [(15, [], 7), (15, [], 3), (15, [[1, i] for i in range(2, 16)], 5)]
        cases += [(15, random_dag(r, 15), r.randint(2, 6)) for _ in range(5)]

        def workload():
            return [Solution().minNumberOfSemesters(n, rel, k) for n, rel, k in cases]

        out, seconds = timed(workload)
        self.assertEqual(out[:3], [3, 5, 4])
        self.assertLess(seconds, 20.0)


if __name__ == "__main__":
    unittest.main()
