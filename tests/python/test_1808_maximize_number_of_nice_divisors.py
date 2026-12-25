import unittest

from helpers import load_solution

module = load_solution("1808-maximize-number-of-nice-divisors.py")
solve = module.Solution().maxNiceDivisors


class MaximizeNumberOfNiceDivisorsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(5), 6)
        self.assertEqual(solve(8), 18)

    def test_all_small(self):
        best = [1]
        for total in range(1, 90):
            best.append(max(part * best[total - part] for part in range(1, total + 1)))
            self.assertEqual(solve(total), best[total] % (10**9 + 7), total)

    def test_large(self):
        self.assertEqual(solve(10**9), 4 * pow(3, (10**9 - 4) // 3, 10**9 + 7) % (10**9 + 7))


if __name__ == "__main__":
    unittest.main()
