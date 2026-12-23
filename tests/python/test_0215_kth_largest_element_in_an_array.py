import unittest

from helpers import load_solution, rng, timed

module = load_solution("0215-kth-largest-element-in-an-array.py")
solve = module.Solution().findKthLargest


class KthLargestElementInAnArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 2, 1, 5, 6, 4], 2), 5)
        self.assertEqual(solve([3, 2, 3, 1, 2, 4, 5, 5, 6], 4), 4)
        self.assertEqual(solve([-10000], 1), -10000)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            nums = [random.randint(-5, 5) for _ in range(random.randint(1, 15))]
            k = random.randint(1, len(nums))
            self.assertEqual(solve(nums, k), sorted(nums, reverse=True)[k - 1])

    def test_large(self):
        ascending = [i // 5 - 10000 for i in range(100000)]
        for nums in (ascending, ascending[::-1], [3] * 100000):
            for k in (1, 50000, 100000):
                result, seconds = timed(solve, nums, k)
                self.assertEqual(result, sorted(nums)[-k])
                self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
