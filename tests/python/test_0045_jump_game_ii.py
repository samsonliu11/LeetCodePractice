import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0045-jump-game-ii.py").Solution


def brute(nums):
    n = len(nums)
    inf = float("inf")
    dp = [inf] * n
    dp[0] = 0
    for i in range(n):
        for j in range(i + 1, min(n, i + nums[i] + 1)):
            dp[j] = min(dp[j], dp[i] + 1)
    return dp[-1]


def reachable(nums):
    reach = 0
    for i, x in enumerate(nums):
        if i > reach:
            return False
        reach = max(reach, i + x)
    return True


class TestJumpGameII(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().jump([2, 3, 1, 1, 4]), 2)
        self.assertEqual(Solution().jump([2, 3, 0, 1, 4]), 2)

    def test_edge_cases(self):
        self.assertEqual(Solution().jump([0]), 0)
        self.assertEqual(Solution().jump([1000]), 0)
        self.assertEqual(Solution().jump([1, 1, 1, 1]), 3)
        self.assertEqual(Solution().jump([1000, 0, 0, 0]), 1)
        self.assertEqual(Solution().jump([1, 2, 0, 1]), 2)

    def test_random_against_brute(self):
        r = rng(45)
        count = 0
        while count < 3000:
            nums = [r.randint(0, r.choice([2, 4, 10])) for _ in range(r.randint(1, 20))]
            if not reachable(nums):
                continue
            count += 1
            self.assertEqual(Solution().jump(nums), brute(nums), nums)

    def test_max_constraints(self):
        ones = [1] * 10**4
        r = rng(1)
        mixed = [r.randint(1, 1000) for _ in range(10**4)]

        def workload():
            return [Solution().jump(ones) for _ in range(20)] + [Solution().jump(mixed)]

        out, seconds = timed(workload)
        self.assertEqual(out[0], 10**4 - 1)
        self.assertGreater(out[-1], 0)
        self.assertLess(seconds, 3.0)


if __name__ == "__main__":
    unittest.main()
