import unittest

from helpers import load_solution, rng, timed

module = load_solution("2398-maximum-number-of-robots-within-budget.py")
solve = module.Solution().maximumRobots


def brute(charge, cost, budget):
    n = len(charge)
    return max([0] + [j - i for i in range(n) for j in range(i + 1, n + 1)
                      if max(charge[i:j]) + (j - i) * sum(cost[i:j]) <= budget])


class MaximumNumberOfRobotsWithinBudgetTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 6, 1, 3, 4], [2, 1, 3, 4, 5], 25), 3)
        self.assertEqual(solve([11, 12, 19], [10, 8, 7], 19), 0)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            n = random.randint(1, 10)
            charge = [random.randint(1, 12) for _ in range(n)]
            cost = [random.randint(1, 5) for _ in range(n)]
            budget = random.randint(1, 90)
            self.assertEqual(solve(charge, cost, budget), brute(charge, cost, budget))

    def test_large(self):
        n = 5 * 10**4
        result, seconds = timed(solve, [10**5] * n, [10**5] * n, 10**15)
        self.assertEqual(result, n)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
