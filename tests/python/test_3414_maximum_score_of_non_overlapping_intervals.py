import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("3414-maximum-score-of-non-overlapping-intervals.py")
solve = module.Solution().maximumWeight


class MaximumScoreOfNonOverlappingIntervalsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 3, 2], [4, 5, 2], [1, 5, 5], [6, 9, 3], [6, 7, 1], [8, 9, 1]]), [2, 3])
        self.assertEqual(solve([[5, 8, 1], [6, 7, 7], [4, 7, 3], [9, 10, 6], [7, 8, 2], [11, 14, 3], [3, 5, 5]]), [1, 3, 5, 6])

    def test_random(self):
        random = rng()
        for _ in range(400):
            intervals = []
            for _ in range(random.randint(1, 8)):
                start = random.randint(1, 12)
                intervals.append([start, start + random.randint(0, 4), random.randint(1, 4)])
            best = (0, [])
            for size in range(1, 5):
                for group in combinations(range(len(intervals)), size):
                    spans = sorted(intervals[i] for i in group)
                    if all(a[1] < b[0] for a, b in zip(spans, spans[1:])):
                        best = min(best, (-sum(s[2] for s in spans), list(group)))
            self.assertEqual(solve(intervals), best[1])

    def test_large(self):
        _, seconds = timed(solve, [[i, i + 3, 1] for i in range(1, 50001)])
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
