import unittest

from helpers import load_solution, rng, timed

module = load_solution("1146-snapshot-array.py")


class SnapshotArrayTest(unittest.TestCase):
    def test_example(self):
        array = module.SnapshotArray(3)
        array.set(0, 5)
        self.assertEqual(array.snap(), 0)
        array.set(0, 6)
        self.assertEqual(array.get(0, 0), 5)

    def test_random_traces(self):
        random = rng()
        for _ in range(300):
            length = random.randint(1, 4)
            array, current, snapshots = module.SnapshotArray(length), [0] * length, []
            for _ in range(80):
                index, action = random.randrange(length), random.randrange(4)
                if action < 2:
                    current[index] = random.randint(0, 10**9)
                    array.set(index, current[index])
                elif action == 2:
                    self.assertEqual(array.snap(), len(snapshots))
                    snapshots.append(current[:])
                elif snapshots:
                    snap = random.randrange(len(snapshots))
                    self.assertEqual(array.get(index, snap), snapshots[snap][index])

    def test_large(self):
        def run():
            array = module.SnapshotArray(50000)
            for value in range(16000):
                array.set(49999, value)
                array.snap()
            return all(array.get(49999, snap) == snap for snap in range(16000))
        correct, seconds = timed(run)
        self.assertTrue(correct)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
