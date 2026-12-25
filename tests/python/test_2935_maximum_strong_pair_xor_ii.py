import unittest

from helpers import load_solution, rng, timed

module = load_solution("2935-maximum-strong-pair-xor-ii.py")
solve = module.Solution().maximumStrongPairXor


class MaximumStrongPairXorIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4, 5]), 7)
        self.assertEqual(solve([10, 100]), 0)
        self.assertEqual(solve([500, 520, 2500, 3000]), 1020)

    def test_random(self):
        random = rng()
        for _ in range(800):
            top = random.choice((10, 100, 2**20 - 1))
            nums = [random.randint(1, top) for _ in range(random.randint(1, 14))]
            self.assertEqual(solve(nums), max(x ^ y for x in nums for y in nums if abs(x - y) <= min(x, y)))

    def test_large(self):
        _, seconds = timed(solve, [2**20 - 1 - 7 * i for i in range(50000)])
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
