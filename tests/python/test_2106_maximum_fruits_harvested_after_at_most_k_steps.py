import unittest

from helpers import load_solution, rng, timed

module = load_solution("2106-maximum-fruits-harvested-after-at-most-k-steps.py")
solve = module.Solution().maxTotalFruits


def brute(fruits, start, k):
    amounts = {at: amount for at, amount in fruits}
    best = 0
    for one in range(k + 1):
        # Walk `one` steps in a direction, then spend the rest in the other.
        for side in (1, -1):
            ends = start + side * one, start + side * one - side * (k - one)
            low, high = min(start, *ends), max(start, *ends)
            best = max(best, sum(amounts.get(at, 0) for at in range(low, high + 1)))
    return best


class MaximumFruitsHarvestedAfterAtMostKStepsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[2, 8], [6, 3], [8, 6]], 5, 4), 9)
        self.assertEqual(solve([[0, 9], [4, 1], [5, 7], [6, 2], [7, 4], [10, 9]], 5, 4), 14)
        self.assertEqual(solve([[0, 3], [6, 4], [8, 5]], 3, 2), 0)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            places = sorted(random.sample(range(16), random.randint(1, 8)))
            fruits = [[at, random.randint(1, 9)] for at in places]
            start, k = random.randint(0, 15), random.randint(0, 20)
            self.assertEqual(solve(fruits, start, k), brute(fruits, start, k), (fruits, start, k))

    def test_large(self):
        n = 10**5
        result, seconds = timed(solve, [[i, 10**4] for i in range(n)], n // 2, 2 * n)
        self.assertEqual(result, n * 10**4)
        self.assertLess(seconds, 1)
        self.assertEqual(solve([[0, 10**4], [2 * n, 1]], n, n - 1), 0)


if __name__ == "__main__":
    unittest.main()
