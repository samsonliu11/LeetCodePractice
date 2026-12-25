import unittest

from helpers import load_solution, rng, timed

module = load_solution("1840-maximum-building-height.py")
solve = module.Solution().maxBuilding


def brute(n, restrictions):
    caps = [0] + [dict(map(tuple, restrictions)).get(i, n) for i in range(2, n + 1)]
    # The pointwise largest valid heights, by relaxing neighbors to a fixed point.
    heights = caps[:]
    for _ in range(n):
        for i in range(n):
            around = heights[max(i - 1, 0):i] + heights[i + 1:i + 2]
            heights[i] = min([heights[i]] + [h + 1 for h in around])
    return max(heights)


class MaximumBuildingHeightTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(5, [[2, 1], [4, 1]]), 2)
        self.assertEqual(solve(6, []), 5)
        self.assertEqual(solve(10, [[5, 3], [2, 5], [7, 4], [10, 3]]), 5)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(2, 12)
            picked = random.sample(range(2, n + 1), random.randint(0, n - 1))
            restrictions = [[i, random.randint(0, 8)] for i in picked]
            self.assertEqual(solve(n, restrictions), brute(n, restrictions))

    def test_large(self):
        self.assertEqual(solve(10**9, []), 10**9 - 1)
        restrictions = [[10**4 * i, 10**9] for i in range(1, 10**5 + 1)]
        result, seconds = timed(solve, 10**9, restrictions)
        self.assertEqual(result, 10**9 - 1)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
