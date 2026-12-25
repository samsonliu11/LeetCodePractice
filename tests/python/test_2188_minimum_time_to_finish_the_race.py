import unittest

from helpers import load_solution, rng, timed

module = load_solution("2188-minimum-time-to-finish-the-race.py")
solve = module.Solution().minimumFinishTime


class MinimumTimeToFinishTheRaceTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[2, 3], [3, 4]], 5, 4), 21)
        self.assertEqual(solve([[1, 10], [2, 2], [3, 4]], 6, 5), 25)

    def test_random(self):
        random = rng()
        for _ in range(500):
            tires = [[random.randint(1, 10), random.randint(2, 4)] for _ in range(random.randint(1, 4))]
            change, laps = random.randint(1, 60), random.randint(1, 12)
            best = [-change] + [0] * laps
            for n in range(1, laps + 1):
                best[n] = change + min(best[n - x] + f * (r**x - 1) // (r - 1) for x in range(1, n + 1) for f, r in tires)
            self.assertEqual(solve(tires, change, laps), best[laps])

    def test_large(self):
        _, seconds = timed(solve, [[1 + i, 2] for i in range(100000)], 100000, 1000)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
