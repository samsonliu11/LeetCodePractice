import unittest
from math import gcd

from helpers import load_solution, rng, timed

Solution = load_solution("0952-largest-component-size-by-common-factor.py").Solution


def brute(nums):
    n = len(nums)
    seen = [False] * n
    best = 0
    for s in range(n):
        if seen[s]:
            continue
        seen[s] = True
        stack, size = [s], 0
        while stack:
            u = stack.pop()
            size += 1
            for v in range(n):
                if not seen[v] and gcd(nums[u], nums[v]) > 1:
                    seen[v] = True
                    stack.append(v)
        best = max(best, size)
    return best


class TestLargestComponentSize(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().largestComponentSize([4, 6, 15, 35]), 4)
        self.assertEqual(Solution().largestComponentSize([20, 50, 9, 63]), 2)
        self.assertEqual(Solution().largestComponentSize([2, 3, 6, 7, 4, 12, 21, 39]), 8)

    def test_edge_cases(self):
        self.assertEqual(Solution().largestComponentSize([1]), 1)
        self.assertEqual(Solution().largestComponentSize([1, 2]), 1)
        self.assertEqual(Solution().largestComponentSize([2, 3, 5, 7]), 1)
        self.assertEqual(Solution().largestComponentSize([99991, 99989, 100000]), 1)
        self.assertEqual(Solution().largestComponentSize([2, 99991 * 1, 4]), 2)

    def test_random_against_brute(self):
        r = rng(952)
        for _ in range(1200):
            hi = r.choice([30, 300, 3000])
            nums = r.sample(range(1, hi + 1), r.randint(1, min(25, hi)))
            self.assertEqual(Solution().largestComponentSize(list(nums)), brute(nums), nums)

    def test_max_constraints(self):
        r = rng(1)
        nums = r.sample(range(1, 10**5 + 1), 2 * 10**4)
        evens = list(range(2, 4 * 10**4 + 1, 2))

        def workload():
            return Solution().largestComponentSize(nums), Solution().largestComponentSize(evens)

        (_, even_size), seconds = timed(workload)
        self.assertEqual(even_size, 2 * 10**4)
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
