import unittest

from helpers import load_solution, rng, timed

module = load_solution("2463-minimum-total-distance-traveled.py")
solve = module.Solution().minimumTotalDistance


def brute(robots, factories):
    def place(i, room):
        if i == len(robots):
            return 0
        return min((abs(robots[i] - spot) + place(i + 1, room[:f] + (room[f] - 1,) + room[f + 1:])
                    for f, (spot, _) in enumerate(factories) if room[f]), default=float("inf"))

    return place(0, tuple(limit for _, limit in factories))


class MinimumTotalDistanceTraveledTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([0, 4, 6], [[2, 2], [6, 2]]), 4)
        self.assertEqual(solve([1, -1], [[-2, 1], [2, 1]]), 2)

    def test_random(self):
        random = rng()
        for _ in range(800):
            robots = random.sample(range(-9, 10), random.randint(1, 5))
            spots = random.sample(range(-9, 10), random.randint(1, 4))
            factories = [[spot, random.randint(0, len(robots))] for spot in spots]
            if sum(limit for _, limit in factories) >= len(robots):
                self.assertEqual(solve(robots, factories), brute(robots, factories))

    def test_large(self):
        robots = [10**9 - i for i in range(100)]
        factories = [[-10**9 + i, 100] for i in range(100)]
        result, seconds = timed(solve, robots, factories)
        self.assertEqual(result, sum(r - (-10**9 + 99) for r in robots))
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
