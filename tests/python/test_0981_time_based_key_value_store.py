import unittest

from helpers import load_solution, rng, timed

module = load_solution("0981-time-based-key-value-store.py")


class TimeBasedKeyValueStoreTest(unittest.TestCase):
    def test_example(self):
        store = module.TimeMap()
        store.set("foo", "bar", 1)
        self.assertEqual(store.get("foo", 1), "bar")
        self.assertEqual(store.get("foo", 3), "bar")
        store.set("foo", "bar2", 4)
        self.assertEqual(store.get("foo", 4), "bar2")
        self.assertEqual(store.get("foo", 5), "bar2")
        self.assertEqual(store.get("foo", 0), "")
        self.assertEqual(store.get("missing", 9), "")

    def test_random_traces(self):
        random = rng()
        for _ in range(200):
            store, writes, now = module.TimeMap(), [], 0
            for step in range(100):
                key = random.choice("abc")
                if random.random() < 0.5:
                    now += random.randint(1, 3)
                    store.set(key, f"v{step}", now)
                    writes.append((key, f"v{step}", now))
                else:
                    query = random.randint(1, now + 3)
                    expected = next((v for k, v, t in reversed(writes) if k == key and t <= query), "")
                    self.assertEqual(store.get(key, query), expected)

    def test_large(self):
        def run():
            store = module.TimeMap()
            for time in range(1, 100001):
                store.set("k", str(time), 2 * time)
            return all(store.get("k", 2 * time + 1) == str(time) for time in range(1, 100001))
        correct, seconds = timed(run)
        self.assertTrue(correct)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
