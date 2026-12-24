import unittest

from helpers import load_solution, timed

module = load_solution("1240-tiling-a-rectangle-with-the-fewest-squares.py")
solve = module.Solution().tilingRectangle


def brute(n, m):
    """Iterative deepening over an explicit occupancy grid."""
    def fill(taken, left):
        free = next((i for i in range(n * m) if not taken >> i & 1), None)
        if free is None:
            return True
        if left == 0:
            return False
        r, c = divmod(free, m)
        for size in range(1, min(n - r, m - c) + 1):
            square = sum(((1 << size) - 1) << ((r + i) * m + c) for i in range(size))
            if taken & square:
                break
            if fill(taken | square, left - 1):
                return True
        return False
    return next(count for count in range(1, n * m + 1) if fill(0, count))


class TilingARectangleWithTheFewestSquaresTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2, 3), 3)
        self.assertEqual(solve(5, 8), 5)
        self.assertEqual(solve(11, 13), 6)
        self.assertEqual(solve(1, 13), 13)

    def test_all_small(self):
        for n in range(1, 8):
            for m in range(1, 8):
                self.assertEqual(solve(n, m), brute(n, m), (n, m))

    def test_large(self):
        def run():
            return [solve(n, m) for n, m in ((13, 13), (12, 13), (13, 11), (13, 10), (13, 9))]
        result, seconds = timed(run)
        self.assertEqual(result[0], 1)
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
