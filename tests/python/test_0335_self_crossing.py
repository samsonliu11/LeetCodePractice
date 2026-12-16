import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0335-self-crossing.py").Solution


def brute(distance):
    x = y = 0
    dirs = [(0, 1), (-1, 0), (0, -1), (1, 0)]
    segs = []
    for i, d in enumerate(distance):
        dx, dy = dirs[i % 4]
        nx, ny = x + dx * d, y + dy * d
        segs.append((min(x, nx), max(x, nx), min(y, ny), max(y, ny)))
        x, y = nx, ny
    for i in range(len(segs)):
        for j in range(i - 1):
            a, b = segs[i], segs[j]
            if a[0] <= b[1] and b[0] <= a[1] and a[2] <= b[3] and b[2] <= a[3]:
                return True
    return False


class TestSelfCrossing(unittest.TestCase):
    def test_examples(self):
        self.assertTrue(Solution().isSelfCrossing([2, 1, 1, 2]))
        self.assertFalse(Solution().isSelfCrossing([1, 2, 3, 4]))
        self.assertTrue(Solution().isSelfCrossing([1, 1, 1, 2, 1]))

    def test_edge_cases(self):
        self.assertFalse(Solution().isSelfCrossing([1]))
        self.assertFalse(Solution().isSelfCrossing([1, 1, 1]))
        self.assertTrue(Solution().isSelfCrossing([1, 1, 1, 1]))
        self.assertTrue(Solution().isSelfCrossing([1, 1, 2, 2, 1, 1]))
        self.assertFalse(Solution().isSelfCrossing([3, 3, 4, 2, 2]))
        self.assertTrue(Solution().isSelfCrossing([1, 1, 2, 1, 1]))

    def test_random_against_brute(self):
        r = rng(335)
        for _ in range(6000):
            dist = [r.randint(1, r.choice([3, 6, 20])) for _ in range(r.randint(1, 12))]
            self.assertEqual(Solution().isSelfCrossing(dist), brute(dist), dist)

    def test_max_constraints(self):
        growing = list(range(1, 10**5 + 1))
        shrinking = growing[::-1]

        def workload():
            return Solution().isSelfCrossing(growing), Solution().isSelfCrossing(shrinking)

        (grow, shrink), seconds = timed(workload)
        self.assertFalse(grow)
        self.assertFalse(shrink)
        self.assertLess(seconds, 3.0)


if __name__ == "__main__":
    unittest.main()
