import unittest

from helpers import load_solution, rng

module = load_solution("3729-count-distinct-subarrays-divisible-by-k-in-sorted-array.py")
solve = module.Solution().numGoodSubarrays


class CountDistinctSubarraysDivisibleByKInSortedArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3], 3), 3)
        self.assertEqual(solve([2, 2, 2, 2, 2, 2], 6), 2)

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(1, 12)
            nums = sorted(random.randint(1, 5) for _ in range(n))
            k = random.randint(1, 12)
            found = {tuple(nums[i:j]) for i in range(n) for j in range(i + 1, n + 1) if sum(nums[i:j]) % k == 0}
            self.assertEqual(solve(nums, k), len(found))


if __name__ == "__main__":
    unittest.main()
