import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("0502-ipo.py")
solve = module.Solution().findMaximizedCapital


def brute(k, w, profits, capital):
    best = w
    for order in permutations(range(len(profits)), min(k, len(profits))):
        money = w
        for i in order:
            if capital[i] > money:
                break
            money += profits[i]
        best = max(best, money)
    return best


class IpoTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2, 0, [1, 2, 3], [0, 1, 1]), 4)
        self.assertEqual(solve(3, 0, [1, 2, 3], [0, 1, 2]), 6)
        self.assertEqual(solve(5, 0, [1], [1]), 0)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(1, 6)
            args = (random.randint(1, 7), random.randint(0, 4), [random.randint(0, 5) for _ in range(n)],
                    [random.randint(0, 10) for _ in range(n)])
            self.assertEqual(solve(*args), brute(*args))

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, n, 10**9, [10000] * n, [10**9] * n)
        self.assertEqual(result, 2 * 10**9)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
