import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("0871-minimum-number-of-refueling-stops.py")
solve = module.Solution().minRefuelStops


def brute(target, start, stations):
    for count in range(len(stations) + 1):
        for chosen in combinations(stations, count):
            reach = start
            for position, fuel in chosen:
                if reach < position:
                    break
                reach += fuel
            else:
                if reach >= target:
                    return count
    return -1


class MinimumNumberOfRefuelingStopsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(1, 1, []), 0)
        self.assertEqual(solve(100, 1, [[10, 100]]), -1)
        self.assertEqual(solve(100, 10, [[10, 60], [20, 30], [30, 30], [60, 40]]), 2)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            target = random.randint(10, 40)
            places = sorted(random.sample(range(1, target), random.randint(0, 8)))
            args = (target, random.randint(1, 15), [[p, random.randint(1, 12)] for p in places])
            self.assertEqual(solve(*args), brute(*args), args)

    def test_large(self):
        result, seconds = timed(solve, 501, 1, [[i, 1] for i in range(1, 501)])
        self.assertEqual(result, 500)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
