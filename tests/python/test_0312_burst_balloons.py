import unittest
from functools import cache

from helpers import load_solution, rng, timed

module = load_solution("0312-burst-balloons.py")
solve = module.Solution().maxCoins


@cache
def brute(nums):
    padded = (1, *nums, 1)
    return max((padded[i - 1] * padded[i] * padded[i + 1] + brute(nums[:i - 1] + nums[i:])
                for i in range(1, len(nums) + 1)), default=0)


class BurstBalloonsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 1, 5, 8]), 167)
        self.assertEqual(solve([1, 5]), 10)
        self.assertEqual(solve([0]), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            nums = [random.randint(0, random.choice((3, 100))) for _ in range(random.randint(1, 8))]
            self.assertEqual(solve(nums), brute(tuple(nums)), nums)

    def test_large(self):
        result, seconds = timed(solve, [100] * 300)
        # Every burst but the last two keeps two full neighbours.
        self.assertEqual(result, 298 * 10**6 + 10**4 + 100)
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
