import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0204-count-primes.py").Solution


def is_prime(x):
    if x < 2:
        return False
    d = 2
    while d * d <= x:
        if x % d == 0:
            return False
        d += 1
    return True


class TestCountPrimes(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().countPrimes(10), 4)
        self.assertEqual(Solution().countPrimes(0), 0)
        self.assertEqual(Solution().countPrimes(1), 0)

    def test_edge_cases(self):
        self.assertEqual(Solution().countPrimes(2), 0)
        self.assertEqual(Solution().countPrimes(3), 1)
        self.assertEqual(Solution().countPrimes(4), 2)
        self.assertEqual(Solution().countPrimes(100), 25)

    def test_random_against_brute(self):
        r = rng(204)
        prefix = [0]
        for x in range(3000):
            prefix.append(prefix[-1] + is_prime(x))
        for _ in range(300):
            n = r.randint(0, 3000)
            self.assertEqual(Solution().countPrimes(n), prefix[n], n)

    def test_max_constraints(self):
        out, seconds = timed(Solution().countPrimes, 5 * 10 ** 6)
        self.assertEqual(out, 348513)
        self.assertLess(seconds, 3.0)


if __name__ == "__main__":
    unittest.main()
