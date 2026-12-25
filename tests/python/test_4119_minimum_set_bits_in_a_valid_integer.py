import unittest

from helpers import load_solution, rng, timed

module = load_solution("4119-minimum-set-bits-in-a-valid-integer.py")
solve = module.Solution().minSetBits


class MinimumSetBitsInAValidIntegerTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([6, 7, 3], 2), 1)
        self.assertEqual(solve([3, 5, 12], 1), 2)
        self.assertEqual(solve([2, 1], 2), -1)

    def test_random(self):
        random = rng()
        for _ in range(120):
            n = random.randint(1, 10)
            k = random.randint(1, min(n, 3))
            nums = [random.randint(1, 63) | random.randint(0, 63) for _ in range(n)]
            windows = []
            for i in range(n - k + 1):
                value = -1
                for x in nums[i:i + k]:
                    value &= x
                windows.append(value)
            expected = min((y.bit_count() for y in range(64) if all(y & x for x in windows)), default=-1)
            self.assertEqual(solve(nums, k), expected)

    def test_large(self):
        result, seconds = timed(solve, [1 << i % 16 for i in range(100000)], 1)
        self.assertEqual(result, 16)
        self.assertLess(seconds, 2)
        _, seconds = timed(solve, [100000 - i for i in range(99999)], 1)
        self.assertLess(seconds, 10)


if __name__ == "__main__":
    unittest.main()
