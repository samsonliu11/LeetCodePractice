import unittest

from helpers import load_solution, rng, timed

module = load_solution("3971-maximum-total-value.py")
solve = module.Solution().maxTotalValue


class MaximumTotalValueTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([6, 5, 4], [2, 1, 1], 4), 19)
        self.assertEqual(solve([7, 2, 2], [3, 2, 1], 2), 11)
        self.assertEqual(solve([4, 3], [5, 4], 5), 7)

    def test_random(self):
        random = rng()
        for _ in range(800):
            n = random.randint(1, 5)
            value, decay = [random.randint(1, 20) for _ in range(n)], [random.randint(1, 6) for _ in range(n)]
            m = random.randint(1, 30)
            gains = sorted((g for v, d in zip(value, decay) for g in range(v, 0, -d)), reverse=True)
            self.assertEqual(solve(value, decay, m), sum(gains[:m]))

    def test_large(self):
        _, seconds = timed(solve, [10**9 - i for i in range(100000)], [1 + i % 7 for i in range(100000)], 10**9)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
