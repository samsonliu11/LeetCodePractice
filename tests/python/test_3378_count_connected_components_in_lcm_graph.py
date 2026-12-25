import unittest
from math import lcm

from helpers import load_solution, rng, timed

module = load_solution("3378-count-connected-components-in-lcm-graph.py")
solve = module.Solution().countComponents


def brute(nums, threshold):
    left, count = set(nums), 0
    while left:
        stack, count = [left.pop()], count + 1
        while stack:
            a = stack.pop()
            near = {b for b in left if lcm(a, b) <= threshold}
            left -= near
            stack += near
    return count


class CountConnectedComponentsInLcmGraphTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 4, 8, 3, 9], 5), 4)
        self.assertEqual(solve([2, 4, 8, 3, 9, 12], 10), 2)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            nums = random.sample(range(1, 41), random.randint(1, 12))
            threshold = random.randint(1, 80)
            self.assertEqual(solve(nums, threshold), brute(nums, threshold), (nums, threshold))

    def test_large(self):
        result, seconds = timed(solve, list(range(100000, 0, -1)), 200000)
        self.assertEqual(result, 1)
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
