import unittest
from itertools import permutations

from helpers import load_solution, rng

module = load_solution("4027-elevator-requests-iii.py")
solve = module.Solution().elevatorRequests


class ElevatorRequestsIiiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(9, 0, [[0, 8], [6, 5]]), 9)
        self.assertEqual(solve(8, 5, [[1, 7], [7, 3]]), 7)
        self.assertEqual(solve(7, 3, [[0, 5], [0, 1], [6, 3]]), 8)

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(1, 12)
            start = random.randrange(n)
            requests = [[random.randint(0, 15), random.randrange(n)] for _ in range(random.randint(1, 5))]
            best = 10**9
            for order in permutations(requests):
                time, at = 0, start
                for arrival, floor in order:
                    time, at = max(time + abs(floor - at), arrival), floor
                best = min(best, time)
            self.assertEqual(solve(n, start, requests), best)


if __name__ == "__main__":
    unittest.main()
