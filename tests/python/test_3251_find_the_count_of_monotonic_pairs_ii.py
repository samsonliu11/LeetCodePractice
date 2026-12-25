import unittest

from helpers import load_solution, rng, timed

module = load_solution("3251-find-the-count-of-monotonic-pairs-ii.py")
solve = module.Solution().countOfPairs


class FindTheCountOfMonotonicPairsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 3, 2]), 4)
        self.assertEqual(solve([5, 5, 5, 5]), 126)

    def test_random(self):
        random = rng()
        for _ in range(500):
            nums = [random.randint(1, 8) for _ in range(random.randint(1, 6))]
            ways = [1] * (nums[0] + 1)
            for last, x in zip(nums, nums[1:]):
                ways = [sum(ways[a] for a in range(min(b, last) + 1) if last - a >= x - b) for b in range(x + 1)]
            self.assertEqual(solve(nums), sum(ways))

    def test_large(self):
        _, seconds = timed(solve, [1000] * 2000)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
