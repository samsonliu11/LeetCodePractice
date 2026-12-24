import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("1383-maximum-performance-of-a-team.py")
solve = module.Solution().maxPerformance


def brute(n, speed, efficiency, k):
    return max(sum(speed[i] for i in team) * min(efficiency[i] for i in team)
               for size in range(1, k + 1) for team in combinations(range(n), size)) % (10**9 + 7)


class MaximumPerformanceOfATeamTest(unittest.TestCase):
    def test_examples(self):
        for k, expected in ((2, 60), (3, 68), (4, 72)):
            self.assertEqual(solve(6, [2, 10, 3, 1, 5, 8], [5, 4, 3, 9, 7, 2], k), expected)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n, limit = random.randint(1, 8), random.choice((6, 10**5))
            args = (n, [random.randint(1, limit) for _ in range(n)], [random.randint(1, limit * 10) for _ in range(n)],
                    random.randint(1, n))
            self.assertEqual(solve(*args), brute(*args), args)

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, n, [10**5] * n, [10**8] * n, n)
        self.assertEqual(result, 10**18 % (10**9 + 7))
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
