import unittest

from helpers import load_solution, rng, timed

module = load_solution("1575-count-all-possible-routes.py")
solve = module.Solution().countRoutes


def brute(locations, city, finish, fuel):
    total = int(city == finish)
    for j, there in enumerate(locations):
        left = fuel - abs(there - locations[city])
        if j != city and left >= 0:
            total += brute(locations, j, finish, left)
    return total


class CountAllPossibleRoutesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 3, 6, 8, 4], 1, 3, 5), 4)
        self.assertEqual(solve([4, 3, 1], 1, 0, 6), 5)
        self.assertEqual(solve([5, 2, 1], 0, 2, 3), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(2, 5)
            locations = random.sample(range(1, 15), n)
            args = random.randrange(n), random.randrange(n), random.randint(1, 9)
            self.assertEqual(solve(locations, *args), brute(locations, *args) % (10**9 + 7))

    def test_large(self):
        result, seconds = timed(solve, list(range(1, 101)), 0, 99, 200)
        self.assertTrue(0 <= result < 10**9 + 7)
        self.assertLess(seconds, 5)
        self.assertEqual(solve([1, 10**9], 0, 1, 200), 0)


if __name__ == "__main__":
    unittest.main()
