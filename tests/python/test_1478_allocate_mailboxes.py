import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("1478-allocate-mailboxes.py")
solve = module.Solution().minDistance


def brute(houses, k):
    spots = range(min(houses), max(houses) + 1)
    return min(sum(min(abs(h - b) for b in boxes) for h in houses)
               for boxes in combinations(spots, k))


class AllocateMailboxesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 4, 8, 10, 20], 3), 5)
        self.assertEqual(solve([2, 3, 5, 12, 18], 2), 9)

    def test_random(self):
        random = rng()
        for _ in range(300):
            houses = random.sample(range(1, 13), random.randint(1, 7))
            k = random.randint(1, len(houses))
            if max(houses) - min(houses) + 1 >= k:
                self.assertEqual(solve(houses, k), brute(houses, k))

    def test_large(self):
        houses = rng().sample(range(1, 10**4 + 1), 100)
        self.assertEqual(solve(houses, 100), 0)
        result, seconds = timed(solve, houses, 50)
        self.assertGreater(result, 0)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
