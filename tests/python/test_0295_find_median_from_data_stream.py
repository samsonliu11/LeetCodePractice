import unittest
from bisect import insort
from statistics import median

from helpers import load_solution, rng, timed

module = load_solution("0295-find-median-from-data-stream.py")


class FindMedianFromDataStreamTest(unittest.TestCase):
    def test_example(self):
        finder = module.MedianFinder()
        finder.addNum(1)
        finder.addNum(2)
        self.assertEqual(finder.findMedian(), 1.5)
        finder.addNum(3)
        self.assertEqual(finder.findMedian(), 2.0)

    def test_random_streams(self):
        random = rng()
        for _ in range(200):
            finder, values = module.MedianFinder(), []
            limit = random.choice((2, 100000))
            for _ in range(60):
                value = random.randint(-limit, limit)
                finder.addNum(value)
                insort(values, value)
                self.assertEqual(finder.findMedian(), median(values))

    def test_large_ordered_streams(self):
        for stream in (range(25000), range(25000, 0, -1)):
            def run():
                finder = module.MedianFinder()
                for value in stream:
                    finder.addNum(value)
                    finder.findMedian()
                return finder.findMedian()
            result, seconds = timed(run)
            self.assertEqual(result, median(stream))
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
