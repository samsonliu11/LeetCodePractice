import unittest

from helpers import load_solution, rng, timed

module = load_solution("2286-booking-concert-tickets-in-groups.py")


class BookingConcertTicketsInGroupsTest(unittest.TestCase):
    def test_examples(self):
        obj = module.BookMyShow(2, 5)
        self.assertEqual(obj.gather(4, 0), [0, 0])
        self.assertEqual(obj.gather(2, 0), [])
        self.assertEqual(obj.scatter(5, 1), True)
        self.assertEqual(obj.scatter(5, 1), False)

    def test_random(self):
        random = rng()
        for _ in range(400):
            n, m = random.randint(1, 7), random.randint(1, 6)
            show, used = module.BookMyShow(n, m), [0] * n
            for _ in range(25):
                k, last = random.randint(1, 9), random.randrange(n)
                if random.random() < 0.5:
                    expected = next(([r, used[r]] for r in range(last + 1) if used[r] + k <= m), [])
                    if expected:
                        used[expected[0]] += k
                    self.assertEqual(show.gather(k, last), expected)
                    continue
                fits = sum(m - u for u in used[:last + 1]) >= k
                self.assertEqual(show.scatter(k, last), fits)
                for r in range(n if fits else 0):
                    count = min(k, m - used[r])
                    used[r] += count
                    k -= count

    def test_large(self):
        def play():
            show = module.BookMyShow(50000, 10**9)
            for i in range(25000):
                show.gather(10**9 - i, 49999)
            return show.scatter(10**9, 49999)

        result, seconds = timed(play)
        self.assertTrue(result)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
