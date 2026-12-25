import unittest

from helpers import load_solution, timed

module = load_solution("1269-number-of-ways-to-stay-in-the-same-place-after-some-steps.py")
solve = module.Solution().numWays


class NumberOfWaysToStayInTheSamePlaceAfterSomeStepsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, 2), 4)
        self.assertEqual(solve(2, 4), 2)
        self.assertEqual(solve(4, 2), 8)

    def test_random(self):

        def walk(at, steps, size):
            if not 0 <= at < size:
                return 0
            if not steps:
                return at == 0
            return sum(walk(at + d, steps - 1, size) for d in (-1, 0, 1))

        for steps in range(1, 9):
            for size in range(1, 7):
                self.assertEqual(solve(steps, size), walk(0, steps, size))

    def test_large(self):
        _, seconds = timed(solve, 500, 10**6)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
