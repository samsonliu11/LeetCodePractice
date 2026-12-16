import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0866-prime-palindrome.py").Solution


def brute_table(limit):
    sieve = bytearray([1]) * (limit + 1)
    sieve[0] = sieve[1] = 0
    for p in range(2, int(limit ** 0.5) + 1):
        if sieve[p]:
            sieve[p * p::p] = bytearray(len(sieve[p * p::p]))
    found = [x for x in range(limit + 1) if sieve[x] and str(x) == str(x)[::-1]]
    return found


class TestPrimePalindrome(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().primePalindrome(6), 7)
        self.assertEqual(Solution().primePalindrome(8), 11)
        self.assertEqual(Solution().primePalindrome(13), 101)

    def test_edge_cases(self):
        self.assertEqual(Solution().primePalindrome(1), 2)
        self.assertEqual(Solution().primePalindrome(2), 2)
        self.assertEqual(Solution().primePalindrome(11), 11)
        self.assertEqual(Solution().primePalindrome(12), 101)
        self.assertEqual(Solution().primePalindrome(10**8), 100030001)
        self.assertEqual(Solution().primePalindrome(9989900), 100030001)

    def test_random_against_brute(self):
        table = brute_table(1100000)
        r = rng(866)
        queries = list(range(1, 400)) + [r.randint(1, 10**6) for _ in range(1500)]
        for n in queries:
            expected = next(x for x in table if x >= n)
            self.assertEqual(Solution().primePalindrome(n), expected, n)

    def test_max_constraints(self):
        r = rng(1)
        queries = [10**8, 9 * 10**7] + [r.randint(10**7, 10**8) for _ in range(5)]

        def workload():
            return [Solution().primePalindrome(n) for n in queries]

        out, seconds = timed(workload)
        self.assertTrue(all(x == 100030001 for x in out))
        self.assertLess(seconds, 10.0)


if __name__ == "__main__":
    unittest.main()
