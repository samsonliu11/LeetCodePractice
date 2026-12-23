import unittest

from helpers import load_solution, rng, timed

module = load_solution("0322-coin-change.py")
solve = module.Solution().coinChange


def brute(coins, amount):
    level, seen, used = {0}, {0}, 0
    while level:
        if amount in level:
            return used
        level = {total + coin for total in level for coin in coins if total + coin <= amount} - seen
        seen |= level
        used += 1
    return -1


class CoinChangeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 5], 11), 3)
        self.assertEqual(solve([2], 3), -1)
        self.assertEqual(solve([1], 0), 0)
        self.assertEqual(solve([2**31 - 1], 10000), -1)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            coins = [random.randint(1, 15) for _ in range(random.randint(1, 4))]
            amount = random.randint(0, 60)
            self.assertEqual(solve(coins, amount), brute(coins, amount))

    def test_large(self):
        result, seconds = timed(solve, list(range(1, 13)), 10000)
        self.assertEqual(result, 834)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
