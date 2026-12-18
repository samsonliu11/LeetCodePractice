import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0391-perfect-rectangle.py").Solution


def brute(rects):
    x1 = min(r[0] for r in rects)
    y1 = min(r[1] for r in rects)
    x2 = max(r[2] for r in rects)
    y2 = max(r[3] for r in rects)
    count = {}
    for a, b, c, d in rects:
        for x in range(a, c):
            for y in range(b, d):
                count[(x, y)] = count.get((x, y), 0) + 1
    return all(count.get((x, y), 0) == 1 for x in range(x1, x2) for y in range(y1, y2))


class TestPerfectRectangle(unittest.TestCase):
    def test_examples(self):
        self.assertTrue(Solution().isRectangleCover([[1, 1, 3, 3], [3, 1, 4, 2], [3, 2, 4, 4], [1, 3, 2, 4], [2, 3, 3, 4]]))
        self.assertFalse(Solution().isRectangleCover([[1, 1, 2, 3], [1, 3, 2, 4], [3, 1, 4, 2], [3, 2, 4, 4]]))
        self.assertFalse(Solution().isRectangleCover([[1, 1, 3, 3], [3, 1, 4, 2], [1, 3, 2, 4], [2, 2, 4, 4]]))

    def test_edge_cases(self):
        self.assertTrue(Solution().isRectangleCover([[0, 0, 1, 1]]))
        self.assertFalse(Solution().isRectangleCover([[0, 0, 1, 1], [0, 0, 1, 1]]))
        self.assertFalse(Solution().isRectangleCover([[0, 0, 1, 1], [0, 1, 1, 2], [0, 0, 1, 2], [0, 0, 1, 2]]))
        self.assertTrue(Solution().isRectangleCover([[-100000, -100000, 0, 100000], [0, -100000, 100000, 100000]]))

    def test_random_against_brute(self):
        r = rng(391)
        for _ in range(1500):
            rects = []
            if r.random() < 0.5:
                # Slice a grid into blocks so true covers are common, then maybe perturb one.
                w, h = r.randint(1, 4), r.randint(1, 4)
                xs = sorted(set([0, w] + [r.randint(0, w) for _ in range(2)]))
                ys = sorted(set([0, h] + [r.randint(0, h) for _ in range(2)]))
                for i in range(len(xs) - 1):
                    for j in range(len(ys) - 1):
                        rects.append([xs[i], ys[j], xs[i + 1], ys[j + 1]])
                if r.random() < 0.5:
                    k = r.randrange(len(rects))
                    rects[k] = [rects[k][0], rects[k][1], rects[k][2] + r.randint(0, 1), rects[k][3] + r.randint(0, 1)]
                if r.random() < 0.3:
                    rects.append(list(r.choice(rects)))
            else:
                for _ in range(r.randint(1, 5)):
                    a, b = r.randint(0, 3), r.randint(0, 3)
                    rects.append([a, b, a + r.randint(1, 2), b + r.randint(1, 2)])
            self.assertEqual(Solution().isRectangleCover(rects), brute(rects), rects)

    def test_max_constraints(self):
        rects = [[i * 5, j * 3, i * 5 + 5, j * 3 + 3] for i in range(100) for j in range(200)]
        out, seconds = timed(Solution().isRectangleCover, rects)
        self.assertTrue(out)
        bad = rects[:-1] + [[0, 0, 1, 1]]
        out2, seconds2 = timed(Solution().isRectangleCover, bad)
        self.assertFalse(out2)
        self.assertLess(seconds + seconds2, 2.0)


if __name__ == "__main__":
    unittest.main()
