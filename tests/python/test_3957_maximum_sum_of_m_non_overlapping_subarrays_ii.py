import unittest
from functools import cache

from helpers import load_solution, rng, timed

module = load_solution("3957-maximum-sum-of-m-non-overlapping-subarrays-ii.py")
solve = module.Solution().maximumSum


class MaximumSumOfMNonOverlappingSubarraysIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([4, 1, -5, 2], 2, 1, 3), 7)
        self.assertEqual(solve([1, 0, 3, 4], 2, 1, 2), 8)
        self.assertEqual(solve([-1, 7, -4], 1, 2, 3), 6)
        self.assertEqual(solve([-3, -4, -1], 2, 1, 2), -1)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 10)
            nums = [random.randint(-9, 7) for _ in range(n)]
            m, (l, r) = random.randint(1, n), sorted((random.randint(1, n), random.randint(1, n)))

            @cache
            def best(i, left, used):
                result = 0 if used else -10**9
                if i < n:
                    result = max(result, best(i + 1, left, used))
                    if left:
                        for size in range(l, min(r, n - i) + 1):
                            result = max(result, sum(nums[i:i + size]) + best(i + size, left - 1, True))
                return result

            self.assertEqual(solve(nums, m, l, r), best(0, m, False))

    def test_large(self):
        random = rng()
        _, seconds = timed(solve, [random.randint(-10**5, 10**5) for _ in range(100000)], 5000, 3, 40000)
        self.assertLess(seconds, 12)


if __name__ == "__main__":
    unittest.main()
