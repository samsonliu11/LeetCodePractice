import unittest

from helpers import load_solution, rng, timed

module = load_solution("0315-count-of-smaller-numbers-after-self.py")
solve = module.Solution().countSmaller


class CountOfSmallerNumbersAfterSelfTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([5, 2, 6, 1]), [2, 1, 1, 0])
        self.assertEqual(solve([-1]), [0])
        self.assertEqual(solve([-1, -1]), [0, 0])

    def test_random(self):
        random = rng()
        for _ in range(2000):
            limit = random.choice((3, 10000))
            nums = [random.randint(-limit, limit) for _ in range(random.randint(1, 15))]
            expected = [sum(later < num for later in nums[i:]) for i, num in enumerate(nums)]
            self.assertEqual(solve(nums), expected)

    def test_large(self):
        nums = [10000 - i // 5 for i in range(100000)]
        result, seconds = timed(solve, nums)
        self.assertEqual(result[0], 99995)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
