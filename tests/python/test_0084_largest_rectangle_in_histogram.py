import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0084-largest-rectangle-in-histogram.py").Solution


def brute(heights):
    best = 0
    for i in range(len(heights)):
        low = heights[i]
        for j in range(i, len(heights)):
            low = min(low, heights[j])
            best = max(best, low * (j - i + 1))
    return best


class TestLargestRectangleArea(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().largestRectangleArea([2, 1, 5, 6, 2, 3]), 10)
        self.assertEqual(Solution().largestRectangleArea([2, 4]), 4)

    def test_edge_cases(self):
        cases = {
            (0,): 0, (7,): 7, (0, 0, 0): 0, (3, 3, 3, 3): 12, (1, 2, 3, 4, 5): 9,
            (5, 4, 3, 2, 1): 9, (2, 0, 2): 2, (1, 10**4, 1): 10**4, (4, 2, 0, 3, 2, 5): 6,
        }
        for heights, expected in cases.items():
            self.assertEqual(Solution().largestRectangleArea(list(heights)), expected, heights)

    def test_input_not_modified(self):
        heights = [2, 1, 5, 6, 2, 3]
        Solution().largestRectangleArea(heights)
        self.assertEqual(heights, [2, 1, 5, 6, 2, 3])

    def test_random_against_brute_force(self):
        r = rng(84)
        for _ in range(3000):
            heights = [r.randint(0, r.choice((3, 10, 10**4))) for _ in range(r.randint(1, 40))]
            self.assertEqual(Solution().largestRectangleArea(heights), brute(heights), heights)

    def test_max_constraints(self):
        n = 10**5
        cases = [[10**4] * n, list(range(n)), [i % 10**4 for i in range(n, 0, -1)],
                 [rng(1).randint(0, 10**4) for _ in range(n)]]
        for heights in cases:
            _, seconds = timed(Solution().largestRectangleArea, heights)
            self.assertLess(seconds, 5.0)
        self.assertEqual(Solution().largestRectangleArea([10**4] * n), 10**9)
        self.assertEqual(Solution().largestRectangleArea(list(range(n))), (n // 2) * (n - n // 2))


if __name__ == "__main__":
    unittest.main()
