import unittest

from helpers import load_solution, rng, timed

module = load_solution("1330-reverse-subarray-to-maximize-array-value.py")
solve = module.Solution().maxValueAfterReverse


def brute(nums):
    best = 0
    for i in range(len(nums)):
        for j in range(i, len(nums)):
            row = nums[:i] + nums[i:j + 1][::-1] + nums[j + 1:]
            best = max(best, sum(abs(a - b) for a, b in zip(row, row[1:])))
    return best


class ReverseSubarrayToMaximizeArrayValueTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 3, 1, 5, 4]), 10)
        self.assertEqual(solve([2, 4, 9, 24, 2, 1, 10]), 68)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            spread = random.choice((3, 20))
            nums = [random.randint(-spread, spread) for _ in range(random.randint(2, 9))]
            self.assertEqual(solve(nums), brute(nums), nums)

    def test_large(self):
        nums = [-(10**5), 10**5] * 5000
        result, seconds = timed(solve, nums)
        self.assertEqual(result, 9999 * 2 * 10**5)
        self.assertLess(seconds, 0.5)


if __name__ == "__main__":
    unittest.main()
