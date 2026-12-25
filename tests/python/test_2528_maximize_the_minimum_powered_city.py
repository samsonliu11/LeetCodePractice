import unittest
from itertools import combinations_with_replacement

from helpers import load_solution, rng, timed

module = load_solution("2528-maximize-the-minimum-powered-city.py")
solve = module.Solution().maxPower


class MaximizeTheMinimumPoweredCityTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 4, 5, 0], 1, 2), 5)
        self.assertEqual(solve([4, 4, 4, 4], 0, 3), 4)

    def test_random(self):
        random = rng()
        for _ in range(400):
            n = random.randint(1, 5)
            stations = [random.randint(0, 4) for _ in range(n)]
            r, k = random.randint(0, n - 1), random.randint(0, 4)
            best = 0
            for extra in combinations_with_replacement(range(n), k):
                now = stations[:]
                for i in extra:
                    now[i] += 1
                best = max(best, min(sum(now[max(0, i - r):i + r + 1]) for i in range(n)))
            self.assertEqual(solve(stations, r, k), best)

    def test_large(self):
        _, seconds = timed(solve, [i % 7 * 1000 for i in range(100000)], 50, 10**9)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
