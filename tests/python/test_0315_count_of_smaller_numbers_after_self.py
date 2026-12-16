import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0315-count-of-smaller-numbers-after-self.py").Solution


def brute(nums):
    return [sum(1 for later in nums[i + 1:] if later < value) for i, value in enumerate(nums)]


class TestCountSmaller(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().countSmaller([5, 2, 6, 1]), [2, 1, 1, 0])
        self.assertEqual(Solution().countSmaller([-1]), [0])
        self.assertEqual(Solution().countSmaller([-1, -1]), [0, 0])

    def test_edge_cases(self):
        self.assertEqual(Solution().countSmaller([10**4, -10**4]), [1, 0])
        self.assertEqual(Solution().countSmaller([1, 2, 3, 4]), [0, 0, 0, 0])
        self.assertEqual(Solution().countSmaller([4, 3, 2, 1]), [3, 2, 1, 0])
        self.assertEqual(Solution().countSmaller([2, 0, 1, 0, 2]), [3, 0, 1, 0, 0])

    def test_random_against_brute_force(self):
        r = rng(315)
        for _ in range(2000):
            bound = r.choice((2, 10, 10**4))
            nums = [r.randint(-bound, bound) for _ in range(r.randint(1, 50))]
            self.assertEqual(Solution().countSmaller(nums), brute(nums), nums)

    def test_max_constraints(self):
        n = 10**5
        descending = [10**4 - (i % (2 * 10**4 + 1)) for i in range(n)]
        random_nums = [rng(1).randint(-10**4, 10**4) for _ in range(n)]
        for nums in (descending, random_nums, [i % 20001 - 10**4 for i in range(n)]):
            result, seconds = timed(Solution().countSmaller, nums)
            self.assertEqual(len(result), n)
            self.assertLess(seconds, 10.0)
        grouped = [10**4 - i // 5 for i in range(n)]
        expected = [n - 5 * (i // 5 + 1) for i in range(n)]
        self.assertEqual(Solution().countSmaller(grouped), expected)


if __name__ == "__main__":
    unittest.main()
