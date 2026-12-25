import unittest
from itertools import product

from helpers import load_solution, rng

module = load_solution("3357-minimize-the-maximum-adjacent-element-difference.py")
solve = module.Solution().minDifference


class MinimizeTheMaximumAdjacentElementDifferenceTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, -1, 10, 8]), 4)
        self.assertEqual(solve([-1, -1, -1]), 0)
        self.assertEqual(solve([-1, 10, -1, 8]), 1)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(2, 7)
            nums = [random.choice((-1, random.randint(1, 14))) for _ in range(n)]
            holes = [i for i, x in enumerate(nums) if x < 0]
            expected = 10**9
            for x in range(1, 15):
                for y in range(x, 15):
                    for fill in product((x, y), repeat=len(holes)):
                        full = nums[:]
                        for i, value in zip(holes, fill):
                            full[i] = value
                        expected = min(expected, max(abs(a - b) for a, b in zip(full, full[1:])))
            self.assertEqual(solve(nums), expected)


if __name__ == "__main__":
    unittest.main()
