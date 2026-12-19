import unittest
from collections import Counter

from helpers import load_solution, rng, timed

Solution = load_solution("1655-distribute-repeating-integers.py").Solution


def brute(nums, quantity):
    left = list(Counter(nums).values())

    def go(i):
        if i == len(quantity):
            return True
        for k in range(len(left)):
            if left[k] >= quantity[i]:
                left[k] -= quantity[i]
                if go(i + 1):
                    return True
                left[k] += quantity[i]
        return False

    return go(0)


class TestCanDistribute(unittest.TestCase):
    def test_examples(self):
        self.assertFalse(Solution().canDistribute([1, 2, 3, 4], [2]))
        self.assertTrue(Solution().canDistribute([1, 2, 3, 3], [2]))
        self.assertTrue(Solution().canDistribute([1, 1, 2, 2], [2, 2]))

    def test_edge_cases(self):
        self.assertTrue(Solution().canDistribute([5], [1]))
        self.assertFalse(Solution().canDistribute([5], [2]))
        self.assertTrue(Solution().canDistribute([1] * 10, [1] * 10))
        self.assertFalse(Solution().canDistribute([1] * 9, [1] * 10))
        self.assertFalse(Solution().canDistribute([1, 1, 1, 2, 2, 2], [2, 2, 2]))
        self.assertTrue(Solution().canDistribute([1, 1, 1, 2, 2, 2], [3, 3]))

    def test_random_against_brute(self):
        r = rng(1655)
        for _ in range(1500):
            nums = [r.randint(1, r.randint(1, 6)) for _ in range(r.randint(1, 30))]
            quantity = [r.randint(1, 6) for _ in range(r.randint(1, 6))]
            self.assertEqual(Solution().canDistribute(nums, quantity), brute(nums, quantity))

    def test_max_constraints(self):
        r = rng(1)
        nums = [r.randint(1, 50) for _ in range(100000)]
        hard_q = [2001 + i for i in range(10)]
        no_q = [100000] * 10

        def workload():
            return [Solution().canDistribute(nums, q) for q in (hard_q, no_q, [1] * 10)]

        out, seconds = timed(workload)
        self.assertEqual(out, [True, False, True])
        self.assertLess(seconds, 10.0)


if __name__ == "__main__":
    unittest.main()
