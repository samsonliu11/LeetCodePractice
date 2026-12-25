import unittest

from helpers import load_solution, rng, timed

module = load_solution("2102-sequentially-ordinal-rank-tracker.py")


class SequentiallyOrdinalRankTrackerTest(unittest.TestCase):
    def test_examples(self):
        tracker = module.SORTracker()
        tracker.add("bradford", 2)
        tracker.add("branford", 3)
        self.assertEqual(tracker.get(), "branford")
        tracker.add("alps", 2)
        self.assertEqual(tracker.get(), "alps")
        tracker.add("orland", 2)
        self.assertEqual(tracker.get(), "bradford")
        tracker.add("orlando", 3)
        self.assertEqual(tracker.get(), "bradford")
        tracker.add("alpine", 2)
        self.assertEqual(tracker.get(), "bradford")
        self.assertEqual(tracker.get(), "orland")

    def test_random(self):
        random = rng()
        for _ in range(200):
            tracker, places, queries = module.SORTracker(), [], 0
            for step in range(60):
                if queries < len(places) and random.random() < 0.5:
                    queries += 1
                    ranked = sorted(places, key=lambda place: (-place[1], place[0]))
                    self.assertEqual(tracker.get(), ranked[queries - 1][0])
                else:
                    name = "".join(random.choices("ab", k=random.randint(1, 10)))
                    if all(name != known for known, _ in places):
                        places.append((name, random.randint(1, 4)))
                        tracker.add(*places[-1])

    def test_large(self):
        names = [format(i, "x").translate({48 + d: 103 + d for d in range(10)}) for i in range(20000)]

        def run():
            tracker = module.SORTracker()
            for i, name in enumerate(names):
                tracker.add(name, i + 1)
            return [tracker.get() for _ in names]

        result, seconds = timed(run)
        self.assertEqual(result, names[::-1])
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
