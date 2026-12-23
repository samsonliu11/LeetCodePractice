import unittest

from helpers import load_solution, rng

module = load_solution("1396-design-underground-system.py")


class DesignUndergroundSystemTest(unittest.TestCase):
    def test_example(self):
        system = module.UndergroundSystem()
        system.checkIn(45, "Leyton", 3)
        system.checkIn(32, "Paradise", 8)
        system.checkIn(27, "Leyton", 10)
        system.checkOut(45, "Waterloo", 15)
        system.checkOut(27, "Waterloo", 20)
        system.checkOut(32, "Cambridge", 22)
        self.assertAlmostEqual(system.getAverageTime("Paradise", "Cambridge"), 14)
        self.assertAlmostEqual(system.getAverageTime("Leyton", "Waterloo"), 11)
        system.checkIn(10, "Leyton", 24)
        self.assertAlmostEqual(system.getAverageTime("Leyton", "Waterloo"), 11)
        system.checkOut(10, "Waterloo", 38)
        self.assertAlmostEqual(system.getAverageTime("Leyton", "Waterloo"), 12)

    def test_random_traces(self):
        random = rng()
        for _ in range(200):
            system, active, trips = module.UndergroundSystem(), {}, {}
            for time in range(1, 150):
                # "A" -> "BC" and "AB" -> "C" must stay separate routes.
                rider, station = random.randint(1, 5), random.choice(("A", "AB", "BC", "C"))
                if rider in active:
                    start, entered = active.pop(rider)
                    system.checkOut(rider, station, time)
                    trips.setdefault((start, station), []).append(time - entered)
                else:
                    active[rider] = (station, time)
                    system.checkIn(rider, station, time)
                for (start, end), times in trips.items():
                    self.assertAlmostEqual(system.getAverageTime(start, end), sum(times) / len(times), 5)


if __name__ == "__main__":
    unittest.main()
