import unittest

from helpers import load_solution, rng, timed

module = load_solution("2276-count-integers-in-intervals.py")


class CountIntegersInIntervalsTest(unittest.TestCase):
    def test_examples(self):
        intervals = module.CountIntervals()
        intervals.add(2, 3)
        intervals.add(7, 10)
        self.assertEqual(intervals.count(), 6)
        intervals.add(5, 8)
        self.assertEqual(intervals.count(), 8)

    def test_random(self):
        random = rng()
        for _ in range(400):
            intervals, points = module.CountIntervals(), set()
            self.assertEqual(intervals.count(), 0)
            for _ in range(25):
                left = random.randint(1, 60)
                right = min(60, left + random.choice((0, 1, 5, 30)))
                intervals.add(left, right)
                points.update(range(left, right + 1))
                self.assertEqual(intervals.count(), len(points))

    def test_large(self):
        def run():
            intervals = module.CountIntervals()
            for i in range(99998, 0, -1):
                intervals.add(10**4 * i, 10**4 * i)
            disjoint = intervals.count()
            intervals.add(1, 10**9)
            return disjoint, intervals.count()

        result, seconds = timed(run)
        self.assertEqual(result, (99998, 10**9))
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
