import unittest

from helpers import load_solution, rng

module = load_solution("0729-my-calendar-i.py")


class MyCalendarITest(unittest.TestCase):
    def test_example(self):
        calendar = module.MyCalendar()
        self.assertTrue(calendar.book(10, 20))
        self.assertFalse(calendar.book(15, 25))
        self.assertTrue(calendar.book(20, 30))

    def test_random_traces(self):
        random = rng()
        for _ in range(1000):
            calendar, booked = module.MyCalendar(), []
            for _ in range(30):
                start = random.randint(0, 38)
                end = random.randint(start + 1, min(40, start + 8))
                free = all(end <= s or e <= start for s, e in booked)
                self.assertEqual(calendar.book(start, end), free)
                if free:
                    booked.append((start, end))

    def test_large(self):
        calendar = module.MyCalendar()
        for i in range(500, 0, -1):
            self.assertTrue(calendar.book(2 * i, 2 * i + 1))
        self.assertFalse(calendar.book(0, 10**9))
        self.assertTrue(calendar.book(1001, 10**9))
        self.assertTrue(calendar.book(0, 2))


if __name__ == "__main__":
    unittest.main()
