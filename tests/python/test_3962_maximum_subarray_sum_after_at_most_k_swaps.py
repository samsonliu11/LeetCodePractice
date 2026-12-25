import unittest

from helpers import load_solution, rng, timed

module = load_solution("3962-maximum-subarray-sum-after-at-most-k-swaps.py")
solve = module.Solution().maxSum


def brute(nums, k):
    layer = seen = {tuple(nums)}
    for _ in range(k):
        following = set()
        for state in layer:
            for i in range(len(state)):
                for j in range(i):
                    row = list(state)
                    row[i], row[j] = row[j], row[i]
                    following.add(tuple(row))
        layer = following - seen
        seen = seen | layer
    return max(sum(s[i:j]) for s in seen for i in range(len(nums)) for j in range(i + 1, len(nums) + 1))


class MaximumSubarraySumAfterAtMostKSwapsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, -1, 0, 2], 1), 3)
        self.assertEqual(solve([4, 3, 2, 4], 2), 13)
        self.assertEqual(solve([-1, -2], 0), -1)

    def test_random(self):
        random = rng()
        for _ in range(400):
            n = random.randint(1, 6)
            nums = [random.randint(-9, 9) for _ in range(n)]
            k = random.randint(0, min(n, 3))
            self.assertEqual(solve(nums, k), brute(nums, k), (nums, k))

    def test_formula(self):
        random = rng(1)
        for _ in range(600):
            n = random.randint(5, 14)
            nums = [random.randint(-20, 20) for _ in range(n)]
            k = random.randint(0, n)
            expected = -10**9
            for i in range(n):
                for j in range(i + 1, n + 1):
                    inside, outside = sorted(nums[i:j]), sorted(nums[:i] + nums[j:], reverse=True)
                    expected = max(expected, sum(inside) + sum(max(0, b - a) for a, b in list(zip(inside, outside))[:k]))
            self.assertEqual(solve(nums, k), expected, (nums, k))

    def test_large(self):
        random = rng(2)
        nums = [random.randint(-10**5, 10**5) for _ in range(1500)]
        for k in (0, 5, 200):
            _, seconds = timed(solve, nums, k)
            self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
