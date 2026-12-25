import unittest

from helpers import load_solution, rng, timed

module = load_solution("0135-candy.py")
solve = module.Solution().candy


def brute(ratings):
    candies, changed = [1] * len(ratings), True
    while changed:
        changed = False
        for i, rating in enumerate(ratings):
            for j in (i - 1, i + 1):
                if 0 <= j < len(ratings) and rating > ratings[j] and candies[i] <= candies[j]:
                    candies[i], changed = candies[j] + 1, True
    return sum(candies)


class CandyTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 0, 2]), 5)
        self.assertEqual(solve([1, 2, 2]), 4)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            ratings = [random.randint(0, 5) for _ in range(random.randint(1, 10))]
            self.assertEqual(solve(ratings), brute(ratings), ratings)

    def test_large(self):
        n = 5 * 10**4
        for ratings in list(range(n)), list(range(n, 0, -1)):
            result, seconds = timed(solve, ratings)
            self.assertEqual(result, n * (n + 1) // 2)
            self.assertLess(seconds, 0.5)


if __name__ == "__main__":
    unittest.main()
