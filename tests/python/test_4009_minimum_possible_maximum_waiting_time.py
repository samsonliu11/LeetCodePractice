import unittest

from helpers import load_solution, rng, timed

module = load_solution("4009-minimum-possible-maximum-waiting-time.py")
solve = module.Solution().minMaxWaitingTime


class MinimumPossibleMaximumWaitingTimeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([6, 8, 4, 6, 5], [16, 13]), 6)
        self.assertEqual(solve([10, 15], [12, 17]), 0)
        self.assertEqual(solve([10, 5], [8, 8]), -1)

    def test_random(self):
        random = rng()
        for _ in range(600):
            demand = [random.randint(1, 6) for _ in range(random.randint(1, 7))]
            fuel = [random.randint(1, 14), random.randint(1, 14)]
            ends = []

            def go(i, now, left, free, longest):
                options = [j for j in range(2) if i < len(demand) and left[j] >= demand[i]]
                if not options:
                    ends.append((-i, longest))
                for j in options:
                    start = max(now, free[j])
                    left2, free2 = left[:], free[:]
                    left2[j] -= demand[i]
                    free2[j] = start + demand[i]
                    go(i + 1, start, left2, free2, max(longest, start - now))

            go(0, 0, fuel, [0, 0], 0)
            served, wait = min(ends)
            self.assertEqual(solve(demand, fuel), wait if served else -1)

    def test_large(self):
        _, seconds = timed(solve, [1, 2] * 25, [50, 50])
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
