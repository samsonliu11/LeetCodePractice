import unittest

from helpers import load_solution, rng, timed

module = load_solution("2818-apply-operations-to-maximize-score.py")
solve = module.Solution().maximumScore


class ApplyOperationsToMaximizeScoreTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([8, 3, 9, 3, 8], 2), 81)
        self.assertEqual(solve([19, 12, 14, 6, 10, 18], 3), 4788)

    def test_random(self):
        random = rng()

        def factors(x):
            return sum(x % p == 0 and all(p % q for q in range(2, p)) for p in range(2, x + 1))

        for _ in range(300):
            n = random.randint(1, 8)
            nums = [random.randint(1, 40) for _ in range(n)]
            k = random.randint(1, n * (n + 1) // 2)
            scores = [factors(x) for x in nums]
            leaders = sorted((nums[max(range(l, r + 1), key=lambda i: (scores[i], -i))]
                              for l in range(n) for r in range(l, n)), reverse=True)
            expected = 1
            for x in leaders[:k]:
                expected = expected * x % (10**9 + 7)
            self.assertEqual(solve(nums, k), expected)

    def test_large(self):
        _, seconds = timed(solve, [99999 - i % 50000 for i in range(100000)], 10**9)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
