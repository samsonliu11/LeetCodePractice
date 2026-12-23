import unittest

from helpers import load_solution, rng, timed

module = load_solution("1353-maximum-number-of-events-that-can-be-attended.py")
solve = module.Solution().maxEvents


def matching(events):
    """Maximum bipartite matching between events and days."""
    day_owner = {}

    def assign(event, seen):
        for day in range(events[event][0], events[event][1] + 1):
            if day not in seen:
                seen.add(day)
                if day not in day_owner or assign(day_owner[day], seen):
                    day_owner[day] = event
                    return True
        return False

    return sum(assign(event, set()) for event in range(len(events)))


class MaximumNumberOfEventsThatCanBeAttendedTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2], [2, 3], [3, 4]]), 3)
        self.assertEqual(solve([[1, 2], [2, 3], [3, 4], [1, 2]]), 4)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            events = []
            for _ in range(random.randint(1, 10)):
                start = random.randint(1, 10)
                events.append([start, random.randint(start, 12)])
            self.assertEqual(solve(events), matching(events))

    def test_large(self):
        for events, expected in (([[1, 100000]] * 100000, 100000), ([[1, 1]] * 100000, 1),
                                 ([[100000, 100000], [1, 1]], 2)):
            result, seconds = timed(solve, events)
            self.assertEqual(result, expected)
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
