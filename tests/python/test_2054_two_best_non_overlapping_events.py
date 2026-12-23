import unittest

from helpers import load_solution, rng, timed

module = load_solution("2054-two-best-non-overlapping-events.py")
solve = module.Solution().maxTwoEvents


def brute(events):
    best = max(value for _, _, value in events)
    for a in events:
        for b in events:
            if a[1] < b[0]:
                best = max(best, a[2] + b[2])
    return best


class TwoBestNonOverlappingEventsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 3, 2], [4, 5, 2], [2, 4, 3]]), 4)
        self.assertEqual(solve([[1, 3, 2], [4, 5, 2], [1, 5, 5]]), 5)
        self.assertEqual(solve([[1, 5, 3], [1, 5, 1], [6, 6, 5]]), 8)

    def test_random(self):
        random = rng()
        for _ in range(4000):
            events = []
            for _ in range(random.randint(2, 9)):
                start = random.randint(1, 10)
                events.append([start, random.randint(start, 12), random.randint(1, 9)])
            self.assertEqual(solve(events), brute(events))

    def test_large(self):
        events = [[day, day, 1000000] for day in range(1, 100001)]
        result, seconds = timed(solve, events)
        self.assertEqual(result, 2000000)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
