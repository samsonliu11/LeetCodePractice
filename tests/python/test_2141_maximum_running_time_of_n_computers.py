import unittest

from helpers import load_solution, rng, timed

module = load_solution("2141-maximum-running-time-of-n-computers.py")
solve = module.Solution().maxRunTime


def brute(n, batteries):
    """Runs the n fullest batteries each minute, which is optimal for unit time steps."""
    left, minutes = sorted(batteries), 0
    while left[-n] > 0:
        for i in range(1, n + 1):
            left[-i] -= 1
        left.sort()
        minutes += 1
    return minutes


class MaximumRunningTimeOfNComputersTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2, [3, 3, 3]), 4)
        self.assertEqual(solve(2, [1, 1, 1, 1]), 2)
        self.assertEqual(solve(1, [10**9]), 10**9)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            batteries = [random.randint(1, random.choice((3, 15))) for _ in range(random.randint(1, 8))]
            n = random.randint(1, len(batteries))
            original = batteries[:]
            self.assertEqual(solve(n, batteries), brute(n, batteries), (n, batteries))
            self.assertEqual(batteries, original)

    def test_large(self):
        result, seconds = timed(solve, 50000, [10**9] * 100000)
        self.assertEqual(result, 2 * 10**9)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
