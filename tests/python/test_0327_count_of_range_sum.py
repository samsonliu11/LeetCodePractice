import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0327-count-of-range-sum.py").Solution


def brute(nums, lower, upper):
    count = 0
    for i in range(len(nums)):
        s = 0
        for j in range(i, len(nums)):
            s += nums[j]
            count += lower <= s <= upper
    return count


class TestCountRangeSum(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().countRangeSum([-2, 5, -1], -2, 2), 3)
        self.assertEqual(Solution().countRangeSum([0], 0, 0), 1)

    def test_edge_cases(self):
        self.assertEqual(Solution().countRangeSum([5], 0, 4), 0)
        self.assertEqual(Solution().countRangeSum([0, 0, 0], 0, 0), 6)
        big = 2**31 - 1
        self.assertEqual(Solution().countRangeSum([big, -(2**31), big], -1, 0), 2)
        self.assertEqual(Solution().countRangeSum([-(2**31)] * 3, -5, 5), 0)

    def test_random_against_brute(self):
        r = rng(327)
        for _ in range(2000):
            n = r.randint(1, 25)
            nums = [r.randint(-6, 6) for _ in range(n)]
            lower = r.randint(-8, 8)
            upper = lower + r.randint(0, 6)
            self.assertEqual(Solution().countRangeSum(nums, lower, upper), brute(nums, lower, upper))

    def test_max_constraints(self):
        r = rng(1)
        nums = [r.randint(-(2**31), 2**31 - 1) for _ in range(100000)]
        zeros = [0] * 100000

        def workload():
            return Solution().countRangeSum(nums, -100000, 100000), Solution().countRangeSum(
                zeros, 1, 100000
            )

        (_, zero_count), seconds = timed(workload)
        self.assertEqual(zero_count, 0)
        self.assertLess(seconds, 8.0)


if __name__ == "__main__":
    unittest.main()
