import unittest

from helpers import load_solution, rng, timed

module = load_solution("1235-maximum-profit-in-job-scheduling.py")
solve = module.Solution().jobScheduling


def brute(jobs):
    best = 0
    for mask in range(1 << len(jobs)):
        chosen = sorted(job for i, job in enumerate(jobs) if mask >> i & 1)
        if all(a[1] <= b[0] for a, b in zip(chosen, chosen[1:])):
            best = max(best, sum(job[2] for job in chosen))
    return best


class MaximumProfitInJobSchedulingTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 3], [3, 4, 5, 6], [50, 10, 40, 70]), 120)
        self.assertEqual(solve([1, 2, 3, 4, 6], [3, 5, 10, 6, 9], [20, 20, 100, 70, 60]), 150)
        self.assertEqual(solve([1, 1, 1], [2, 3, 4], [5, 6, 4]), 6)

    def test_random(self):
        random = rng()
        for _ in range(600):
            jobs = []
            for _ in range(random.randint(1, 8)):
                start = random.randint(1, 10)
                jobs.append((start, start + random.randint(1, 5), random.randint(1, 10)))
            self.assertEqual(solve(*map(list, zip(*jobs))), brute(jobs))

    def test_large(self):
        n = 50000
        starts = list(range(1, n + 1))
        result, seconds = timed(solve, starts, [s + 1 for s in starts], [10000] * n)
        self.assertEqual(result, 10000 * n)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
