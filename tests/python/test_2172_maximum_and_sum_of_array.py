import unittest

from helpers import load_solution, rng, timed

module = load_solution("2172-maximum-and-sum-of-array.py")
solve = module.Solution().maximumANDSum


def brute(nums, slots):
    def place(i, room):
        if i == len(nums):
            return 0
        return max((nums[i] & (s + 1)) + place(i + 1, room[:s] + (room[s] - 1,) + room[s + 1:])
                   for s in range(slots) if room[s])

    return place(0, (2,) * slots)


class MaximumAndSumOfArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4, 5, 6], 3), 9)
        self.assertEqual(solve([1, 3, 10, 4, 7, 1], 9), 24)

    def test_random(self):
        random = rng()
        for _ in range(400):
            slots = random.randint(1, 4)
            nums = [random.randint(1, 15) for _ in range(random.randint(1, min(6, 2 * slots)))]
            self.assertEqual(solve(nums, slots), brute(nums, slots))

    def test_large(self):
        result, seconds = timed(solve, [15] * 18, 9)
        self.assertEqual(result, 90)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
