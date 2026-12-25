import unittest

from helpers import load_solution, rng, timed

module = load_solution("3655-xor-after-range-multiplication-queries-ii.py")
solve = module.Solution().xorAfterQueries


class XorAfterRangeMultiplicationQueriesIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 1, 1], [[0, 2, 1, 4]]), 4)
        self.assertEqual(solve([2, 3, 1, 5, 4], [[1, 4, 2, 3], [0, 2, 1, 2]]), 31)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(1, 15)
            nums = [random.randint(1, 10**9) for _ in range(n)]
            queries, now = [], nums[:]
            for _ in range(random.randint(1, 12)):
                left, right = sorted((random.randrange(n), random.randrange(n)))
                step, factor = random.randint(1, min(n, 4)), random.randint(1, 10**5)
                queries.append([left, right, step, factor])
                for i in range(left, right + 1, step):
                    now[i] = now[i] * factor % (10**9 + 7)
            expected = 0
            for x in now:
                expected ^= x
            self.assertEqual(solve(nums, queries), expected)

    def test_large(self):
        # One long update for every residue of every step up to 446: the most expensive mix.
        n = 100000
        queries = [[start, n - 1, step, 99991] for step in range(1, 447) for start in range(step)]
        _, seconds = timed(solve, [10**9] * n, queries)
        self.assertLess(seconds, 12)


if __name__ == "__main__":
    unittest.main()
