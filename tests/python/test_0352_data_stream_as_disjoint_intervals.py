import unittest

from helpers import load_solution, rng, timed

module = load_solution("0352-data-stream-as-disjoint-intervals.py")


def brute(values):
    intervals = []
    for value in sorted(values):
        if intervals and intervals[-1][1] == value - 1:
            intervals[-1][1] = value
        else:
            intervals.append([value, value])
    return intervals


class DataStreamAsDisjointIntervalsTest(unittest.TestCase):
    def test_example(self):
        ranges = module.SummaryRanges()
        self.assertEqual(ranges.getIntervals(), [])
        expected = ([[1, 1]], [[1, 1], [3, 3]], [[1, 1], [3, 3], [7, 7]], [[1, 3], [7, 7]], [[1, 3], [6, 7]])
        for value, intervals in zip((1, 3, 7, 2, 6), expected):
            ranges.addNum(value)
            self.assertEqual(ranges.getIntervals(), intervals)

    def test_random(self):
        random = rng()
        for _ in range(400):
            ranges, seen, limit = module.SummaryRanges(), set(), random.choice((10, 60))
            for _ in range(60):
                value = random.randint(0, limit)
                ranges.addNum(value)
                seen.add(value)
                self.assertEqual(ranges.getIntervals(), brute(seen))

    def test_large(self):
        def run():
            ranges = module.SummaryRanges()
            for value in (*range(0, 10001, 2), *range(1, 10001, 2), *range(10001)):
                ranges.addNum(value)
            return ranges.getIntervals()
        result, seconds = timed(run)
        self.assertEqual(result, [[0, 10000]])
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
