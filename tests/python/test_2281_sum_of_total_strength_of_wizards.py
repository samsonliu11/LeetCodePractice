import unittest

from helpers import load_solution, rng, timed

module = load_solution("2281-sum-of-total-strength-of-wizards.py")
solve = module.Solution().totalStrength


def brute(strength):
    n = len(strength)
    return sum(min(strength[i:j]) * sum(strength[i:j]) for i in range(n) for j in range(i + 1, n + 1)) % (10**9 + 7)


class SumOfTotalStrengthOfWizardsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 1, 2]), 44)
        self.assertEqual(solve([5, 4, 6]), 213)
        self.assertEqual(solve([10**9]), 10**18 % (10**9 + 7))

    def test_random(self):
        random = rng()
        for _ in range(2000):
            limit = random.choice((2, 6, 10**9))
            strength = [random.randint(1, limit) for _ in range(random.randint(1, 20))]
            self.assertEqual(solve(strength), brute(strength), strength)

    def test_large(self):
        n = 100000
        for strength in ([10**9] * n, list(range(1, n + 1)), list(range(n, 0, -1))):
            self.assertLess(timed(solve, strength)[1], 2)
        # Equal values reduce to v^2 times the total length of all subarrays.
        self.assertEqual(solve([3] * n), 9 * n * (n + 1) * (n + 2) // 6 % (10**9 + 7))


if __name__ == "__main__":
    unittest.main()
