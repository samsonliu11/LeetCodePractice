import unittest

from helpers import load_solution, rng, timed

module = load_solution("3072-distribute-elements-into-two-arrays-ii.py")
solve = module.Solution().resultArray


def brute(nums):
    first, second = [nums[0]], [nums[1]]
    for value in nums[2:]:
        a, b = (sum(x > value for x in side) for side in (first, second))
        if a > b or a == b and len(first) <= len(second):
            first.append(value)
        else:
            second.append(value)
    return first + second


class DistributeElementsIntoTwoArraysIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 1, 3, 3]), [2, 3, 1, 3])
        self.assertEqual(solve([5, 14, 3, 1, 2]), [5, 3, 1, 2, 14])
        self.assertEqual(solve([3, 3, 3, 3]), [3, 3, 3, 3])

    def test_random(self):
        random = rng()
        for _ in range(2000):
            nums = [random.randint(1, 8) for _ in range(random.randint(3, 20))]
            self.assertEqual(solve(nums), brute(nums))

    def test_large(self):
        nums = rng().sample(range(1, 10**9), 10**5)
        result, seconds = timed(solve, nums)
        self.assertEqual(sorted(result), sorted(nums))
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
