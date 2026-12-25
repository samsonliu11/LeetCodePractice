import unittest

from helpers import load_solution, rng, timed

module = load_solution("0188-best-time-to-buy-and-sell-stock-iv.py")
solve = module.Solution().maxProfit


def brute(k, prices):
    if len(prices) < 2 or not k:
        return 0
    best = brute(k, prices[1:])
    for day in range(1, len(prices)):
        gain = prices[day] - prices[0]
        if gain > 0:
            best = max(best, gain + brute(k - 1, prices[day + 1:]))
    return best


class BestTimeToBuyAndSellStockIvTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2, [2, 4, 1]), 2)
        self.assertEqual(solve(2, [3, 2, 6, 5, 0, 3]), 7)

    def test_random(self):
        random = rng()
        for _ in range(800):
            prices = [random.randint(0, 9) for _ in range(random.randint(1, 9))]
            k = random.randint(1, 5)
            self.assertEqual(solve(k, prices), brute(k, prices))

    def test_large(self):
        result, seconds = timed(solve, 100, [0, 1000] * 500)
        self.assertEqual(result, 100000)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
