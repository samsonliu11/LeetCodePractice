import unittest
from functools import lru_cache

from helpers import load_solution, rng, timed

Solution = load_solution("0321-create-maximum-number.py").Solution


def brute(nums1, nums2, k):
    a, b = tuple(nums1), tuple(nums2)

    @lru_cache(maxsize=None)
    def go(i, j, r):
        if r == 0:
            return ()
        best = None
        for p in range(i, len(a)):
            if len(a) - p - 1 + len(b) - j >= r - 1:
                cand = (a[p],) + go(p + 1, j, r - 1)
                best = cand if best is None or cand > best else best
        for q in range(j, len(b)):
            if len(a) - i + len(b) - q - 1 >= r - 1:
                cand = (b[q],) + go(i, q + 1, r - 1)
                best = cand if best is None or cand > best else best
        return best

    return list(go(0, 0, k))


def random_digits(r, n):
    return [r.randint(1, 9)] + [r.randint(0, 9) for _ in range(n - 1)]


class TestCreateMaximumNumber(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().maxNumber([3, 4, 6, 5], [9, 1, 2, 5, 8, 3], 5), [9, 8, 6, 5, 3])
        self.assertEqual(Solution().maxNumber([6, 7], [6, 0, 4], 5), [6, 7, 6, 0, 4])
        self.assertEqual(Solution().maxNumber([3, 9], [8, 9], 3), [9, 8, 9])

    def test_edge_cases(self):
        self.assertEqual(Solution().maxNumber([1], [1], 1), [1])
        self.assertEqual(Solution().maxNumber([1], [2], 2), [2, 1])
        self.assertEqual(Solution().maxNumber([6, 7, 5], [4, 8, 1], 3), [8, 7, 5])
        self.assertEqual(Solution().maxNumber([2, 5, 6, 4, 4, 0], [7, 3, 8, 0, 6, 5, 7, 6, 2], 15),
                         [7, 3, 8, 2, 5, 6, 4, 4, 0, 6, 5, 7, 6, 2, 0])

    def test_random_against_brute(self):
        r = rng(321)
        for _ in range(800):
            a = random_digits(r, r.randint(1, 6))
            b = random_digits(r, r.randint(1, 6))
            k = r.randint(1, len(a) + len(b))
            self.assertEqual(Solution().maxNumber(list(a), list(b), k), brute(a, b, k), (a, b, k))

    def test_max_constraints(self):
        r = rng(1)
        a = random_digits(r, 500)
        b = random_digits(r, 500)
        same = [9] * 500

        def workload():
            return (Solution().maxNumber(a, b, 500), Solution().maxNumber(same, same, 1000),
                    Solution().maxNumber(a, b, 1000))

        (x, y, z), seconds = timed(workload)
        self.assertEqual(len(x), 500)
        self.assertEqual(y, [9] * 1000)
        self.assertEqual(sorted(z), sorted(a + b))
        self.assertLess(seconds, 20.0)


if __name__ == "__main__":
    unittest.main()
