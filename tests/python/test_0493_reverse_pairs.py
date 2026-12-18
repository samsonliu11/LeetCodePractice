import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0493-reverse-pairs.py").Solution


def brute(nums):
    n = len(nums)
    return sum(nums[i] > 2 * nums[j] for i in range(n) for j in range(i + 1, n))


class TestReversePairs(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().reversePairs([1, 3, 2, 3, 1]), 2)
        self.assertEqual(Solution().reversePairs([2, 4, 3, 5, 1]), 3)

    def test_edge_cases(self):
        self.assertEqual(Solution().reversePairs([7]), 0)
        self.assertEqual(Solution().reversePairs([-5, -5]), 1)
        self.assertEqual(Solution().reversePairs([2 ** 31 - 1, -(2 ** 31)]), 1)
        self.assertEqual(Solution().reversePairs([2, 1]), 0)
        self.assertEqual(Solution().reversePairs([0, 0, 0]), 0)

    def test_random_against_brute(self):
        r = rng(493)
        for _ in range(1500):
            nums = [r.randint(-20, 20) for _ in range(r.randint(1, 30))]
            self.assertEqual(Solution().reversePairs(nums), brute(nums), nums)

    def test_max_constraints(self):
        r = rng(4930)
        nums = [r.randint(-(2 ** 31), 2 ** 31 - 1) for _ in range(5 * 10 ** 4)]
        desc = list(range(5 * 10 ** 4, 0, -1))
        out, seconds = timed(lambda: [Solution().reversePairs(nums), Solution().reversePairs(desc)])
        self.assertEqual(out[1], sum(max(0, 5 * 10 ** 4 - 2 * v) for v in desc))
        self.assertLess(seconds, 4.0)


if __name__ == "__main__":
    unittest.main()
