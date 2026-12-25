import unittest

from helpers import load_solution, rng, timed

module = load_solution("0675-cut-off-trees-for-golf-event.py")
solve = module.Solution().cutOffTree


def brute(forest):
    rows, cols = len(forest), len(forest[0])
    far = float("inf")
    cells = [(r, c) for r in range(rows) for c in range(cols) if forest[r][c]]
    dist = {(a, b): 0 if a == b else 1 if abs(a[0] - b[0]) + abs(a[1] - b[1]) == 1 else far
            for a in cells for b in cells}
    for via in cells:
        for a in cells:
            for b in cells:
                dist[a, b] = min(dist[a, b], dist[a, via] + dist[via, b])
    stops = [(0, 0)] + sorted((c for c in cells if forest[c[0]][c[1]] > 1),
                              key=lambda c: forest[c[0]][c[1]])
    total = sum(dist.get(leg, far) for leg in zip(stops, stops[1:]))
    return -1 if total == far else total


class CutOffTreesForGolfEventTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2, 3], [0, 0, 4], [7, 6, 5]]), 6)
        self.assertEqual(solve([[1, 2, 3], [0, 0, 0], [7, 6, 5]]), -1)
        self.assertEqual(solve([[2, 3, 4], [0, 0, 5], [8, 7, 6]]), 6)

    def test_random(self):
        random = rng()
        for _ in range(300):
            rows, cols = random.randint(1, 4), random.randint(1, 4)
            heights = random.sample(range(2, 40), rows * cols)
            forest = [[random.choice((0, 1, heights.pop(), heights.pop())) if len(heights) > 1 else 1
                       for _ in range(cols)] for _ in range(rows)]
            if max(map(max, forest)) < 2:
                continue
            self.assertEqual(solve(forest), brute(forest), forest)

    def test_blocked_start(self):
        self.assertEqual(solve([[0, 2]]), -1)
        self.assertEqual(solve([[2]]), 0)

    def test_large(self):
        random = rng()
        heights = random.sample(range(2, 10**9), 2500)
        grid = [[heights.pop() for _ in range(50)] for _ in range(50)]
        result, seconds = timed(solve, grid)
        self.assertGreater(result, 0)
        self.assertLess(seconds, 5)
        # A serpentine corridor maximizes walking distance.
        snake = [[grid[r][c] if r % 2 == 0 or c == (24 if r % 4 == 1 else 0) else 0
                  for c in range(25)] for r in range(25)]
        result, seconds = timed(solve, snake)
        self.assertGreater(result, 0)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
