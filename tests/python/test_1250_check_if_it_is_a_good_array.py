import unittest

from helpers import load_solution, rng

module = load_solution("1250-check-if-it-is-a-good-array.py")
solve = module.Solution().isGoodArray


def brute(nums, reach=12):
    sums = {0}
    for num in nums:
        sums |= {s + num * factor for s in sums for factor in range(-reach, reach + 1)}
    return 1 in sums


class CheckIfItIsAGoodArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([12, 5, 7, 23]), True)
        self.assertEqual(solve([29, 6, 10]), True)
        self.assertEqual(solve([3, 6]), False)

    def test_random(self):
        random = rng()
        for _ in range(300):
            nums = [random.randint(1, 12) for _ in range(random.randint(1, 3))]
            self.assertEqual(solve(nums), brute(nums), nums)

    def test_large(self):
        self.assertFalse(solve([10**9] * 10**5))
        self.assertTrue(solve([10**9] * 99999 + [999999937]))


if __name__ == "__main__":
    unittest.main()
