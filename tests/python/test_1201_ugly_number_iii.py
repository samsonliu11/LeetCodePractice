import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("1201-ugly-number-iii.py").Solution


def brute(n, a, b, c):
    x = 0
    while n:
        x += 1
        if x % a == 0 or x % b == 0 or x % c == 0:
            n -= 1
    return x


class TestNthUglyNumber(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().nthUglyNumber(3, 2, 3, 5), 4)
        self.assertEqual(Solution().nthUglyNumber(4, 2, 3, 4), 6)
        self.assertEqual(Solution().nthUglyNumber(5, 2, 11, 13), 10)

    def test_edge_cases(self):
        self.assertEqual(Solution().nthUglyNumber(1, 1, 1, 1), 1)
        self.assertEqual(Solution().nthUglyNumber(10**9, 1, 1, 1), 10**9)
        self.assertEqual(Solution().nthUglyNumber(1, 10**9, 10**9, 10**9), 10**9)
        self.assertEqual(Solution().nthUglyNumber(2, 10**9, 10**9, 10**9), 2 * 10**9)
        self.assertEqual(Solution().nthUglyNumber(1000000000, 2, 217983653, 336916467), 1999999984)

    def test_random_against_brute(self):
        r = rng(1201)
        for _ in range(2000):
            a, b, c = (r.randint(1, 30) for _ in range(3))
            n = r.randint(1, 60)
            self.assertEqual(Solution().nthUglyNumber(n, a, b, c), brute(n, a, b, c))

    def test_max_constraints(self):
        r = rng(1)
        cases = []
        for _ in range(20000):
            a, b, c = r.randint(1, 10**6), r.randint(1, 1000), r.randint(1, 1000)
            cases.append((r.randint(1, 2 * 10**9 // max(a, b, c)), a, b, c))

        def workload():
            return [Solution().nthUglyNumber(*case) for case in cases]

        out, seconds = timed(workload)
        self.assertTrue(all(1 <= x <= 2 * 10**9 for x in out))
        self.assertLess(seconds, 8.0)


if __name__ == "__main__":
    unittest.main()
