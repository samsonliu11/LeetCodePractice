import unittest

from helpers import load_solution, rng, timed

module = load_solution("3459-length-of-longest-v-shaped-diagonal-segment.py")
solve = module.Solution().lenOfVDiagonal


class LengthOfLongestVShapedDiagonalSegmentTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[2, 2, 1, 2, 2], [2, 0, 2, 2, 0], [2, 0, 1, 1, 0], [1, 0, 2, 2, 2], [2, 0, 0, 2, 2]]), 5)
        self.assertEqual(solve([[2, 2, 2, 2, 2], [2, 0, 2, 2, 0], [2, 0, 1, 1, 0], [1, 0, 2, 2, 2], [2, 0, 0, 2, 2]]), 4)
        self.assertEqual(solve([[1, 2, 2, 2, 2], [2, 2, 2, 2, 0], [2, 0, 0, 0, 0], [0, 0, 2, 2, 2], [2, 0, 0, 2, 0]]), 5)
        self.assertEqual(solve([[1]]), 1)

    def test_random(self):
        random = rng()
        around = ((1, 1), (1, -1), (-1, -1), (-1, 1))
        for _ in range(400):
            n, m = random.randint(1, 7), random.randint(1, 7)
            grid = [[(1 if random.random() < 0.2 else 2 if (i % 2 == 0) ^ (random.random() < 0.15) else 0)
                     for _ in range(m)] for i in range(n)]

            def walk(i, j, d, wanted, turned):
                di, dj = around[d]
                i, j = i + di, j + dj
                if not (0 <= i < n and 0 <= j < m and grid[i][j] == wanted):
                    return 0
                best = walk(i, j, d, 2 - wanted, turned)
                if not turned:
                    best = max(best, walk(i, j, (d + 1) % 4, 2 - wanted, True))
                return best + 1

            expected = max((1 + walk(i, j, d, 2, False) for i in range(n) for j in range(m) if grid[i][j] == 1
                            for d in range(4)), default=0)
            self.assertEqual(solve(grid), expected)

    def test_large(self):
        _, seconds = timed(solve, [[1 if j == 0 else 2 if j % 2 else 0 for j in range(500)] for _ in range(500)])
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
