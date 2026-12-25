import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("3444-minimum-increments-for-target-multiples-in-an-array.py")
solve = module.Solution().minimumIncrements


class MinimumIncrementsForTargetMultiplesInAnArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3], [4]), 1)
        self.assertEqual(solve([8, 4], [10, 5]), 2)
        self.assertEqual(solve([7, 9, 10], [7]), 0)

    def test_random(self):
        random = rng()
        for _ in range(300):
            nums = [random.randint(1, 20) for _ in range(random.randint(1, 5))]
            target = [random.randint(1, 12) for _ in range(random.randint(1, min(4, len(nums))))]
            expected = 10**9
            for owner in product(range(len(nums)), repeat=len(target)):
                total = 0
                for i, x in enumerate(nums):
                    wanted = [y for y, who in zip(target, owner) if who == i]
                    while any(x % y for y in wanted):
                        x += 1
                        total += 1
                expected = min(expected, total)
            self.assertEqual(solve(nums, target), expected)

    def test_large(self):
        _, seconds = timed(solve, [1 + i % 10000 for i in range(50000)], [9973, 9967, 9949, 9941])
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
