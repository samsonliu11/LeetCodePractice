import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0134-gas-station.py").Solution


def valid_starts(gas, cost):
    n = len(gas)
    starts = []
    for s in range(n):
        tank = 0
        for k in range(n):
            i = (s + k) % n
            tank += gas[i] - cost[i]
            if tank < 0:
                break
        else:
            starts.append(s)
    return starts


class TestGasStation(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().canCompleteCircuit([1, 2, 3, 4, 5], [3, 4, 5, 1, 2]), 3)
        self.assertEqual(Solution().canCompleteCircuit([2, 3, 4], [3, 4, 3]), -1)

    def test_edge_cases(self):
        self.assertEqual(Solution().canCompleteCircuit([5], [4]), 0)
        self.assertEqual(Solution().canCompleteCircuit([0], [1]), -1)
        self.assertEqual(Solution().canCompleteCircuit([3, 1, 1], [1, 2, 2]), 0)
        self.assertEqual(Solution().canCompleteCircuit([1, 1, 3], [2, 2, 1]), 2)
        self.assertEqual(Solution().canCompleteCircuit([4, 0], [1, 3]), 0)

    def test_random_against_brute(self):
        r = rng(134)
        checked = 0
        while checked < 2000:
            n = r.randint(1, 12)
            gas = [r.randint(0, 6) for _ in range(n)]
            cost = [r.randint(0, 6) for _ in range(n)]
            starts = valid_starts(gas, cost)
            if len(starts) > 1:
                continue
            checked += 1
            self.assertEqual(Solution().canCompleteCircuit(gas, cost), starts[0] if starts else -1)

    def test_max_constraints(self):
        n = 100000
        gas = [1] * n
        cost = [1] * n
        gas[n - 1] = 2
        cost[n - 2] = 2
        down = [10**4] * n
        up = [0] * n

        def workload():
            return [Solution().canCompleteCircuit(gas, cost) for _ in range(20)] + [
                Solution().canCompleteCircuit(up, down)
            ]

        out, seconds = timed(workload)
        self.assertEqual(out[0], n - 1)
        self.assertEqual(out[-1], -1)
        self.assertLess(seconds, 4.0)


if __name__ == "__main__":
    unittest.main()
