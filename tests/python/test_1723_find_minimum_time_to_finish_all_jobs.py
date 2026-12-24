import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("1723-find-minimum-time-to-finish-all-jobs.py")
solve = module.Solution().minimumTimeRequired


def brute(jobs, k):
    best = sum(jobs)
    for owners in product(range(k), repeat=len(jobs)):
        loads = [0] * k
        for job, owner in zip(jobs, owners):
            loads[owner] += job
        best = min(best, max(loads))
    return best


class FindMinimumTimeToFinishAllJobsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 2, 3], 3), 3)
        self.assertEqual(solve([1, 2, 4, 7, 8], 2), 11)
        self.assertEqual(solve([10**7], 1), 10**7)

    def test_random(self):
        random = rng()
        for _ in range(500):
            jobs = [random.randint(1, random.choice((5, 20, 10**7))) for _ in range(random.randint(1, 6))]
            k = random.randint(1, len(jobs))
            self.assertEqual(solve(jobs, k), brute(jobs, k), (jobs, k))

    def test_large(self):
        random = rng()
        for k in range(1, 13):
            for low in (1, 9 * 10**6):
                jobs = [random.randint(low, 10**7) for _ in range(12)]
                result, seconds = timed(solve, jobs, k)
                self.assertGreaterEqual(result * k, sum(jobs))
                self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
