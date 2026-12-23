import unittest

from helpers import load_solution, rng, timed

module = load_solution("1751-maximum-number-of-events-that-can-be-attended-ii.py")
solve = module.Solution().maxValue


def brute(events, k):
    best = 0
    for mask in range(1 << len(events)):
        chosen = sorted(event for i, event in enumerate(events) if mask >> i & 1)
        if len(chosen) <= k and all(a[1] < b[0] for a, b in zip(chosen, chosen[1:])):
            best = max(best, sum(event[2] for event in chosen))
    return best


class MaximumNumberOfEventsThatCanBeAttendedIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2, 4], [3, 4, 3], [2, 3, 1]], 2), 7)
        self.assertEqual(solve([[1, 2, 4], [3, 4, 3], [2, 3, 10]], 2), 10)
        self.assertEqual(solve([[1, 1, 1], [2, 2, 2], [3, 3, 3], [4, 4, 4]], 3), 9)

    def test_random(self):
        random = rng()
        for _ in range(600):
            events = []
            for _ in range(random.randint(1, 8)):
                start = random.randint(1, 10)
                events.append([start, random.randint(start, 12), random.randint(1, 9)])
            k = random.randint(1, len(events))
            self.assertEqual(solve(events, k), brute(events, k))

    def test_large(self):
        for n, k in ((1000, 1000), (10**6, 1), (2000, 500)):
            events = [[day, day, 1000000] for day in range(1, n + 1)]
            result, seconds = timed(solve, events, k)
            self.assertEqual(result, 1000000 * k)
            self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
