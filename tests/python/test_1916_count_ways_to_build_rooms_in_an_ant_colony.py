import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("1916-count-ways-to-build-rooms-in-an-ant-colony.py")
solve = module.Solution().waysToBuildRooms


def brute(plan):
    n, total = len(plan), 0
    for order in permutations(range(1, n)):
        when = {room: i for i, room in enumerate((0, *order))}
        total += all(when[plan[room]] < when[room] for room in range(1, n))
    return total


class CountWaysToBuildRoomsInAnAntColonyTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([-1, 0, 1]), 1)
        self.assertEqual(solve([-1, 0, 0, 1, 2]), 6)

    def test_random(self):
        random = rng()
        for _ in range(200):
            n = random.randint(2, 7)
            names = list(range(1, n))
            random.shuffle(names)
            names = [0] + names
            plan = [-1] * n
            for i in range(1, n):
                plan[names[i]] = names[random.randrange(i)]
            self.assertEqual(solve(plan), brute(plan), plan)

    def test_large(self):
        n = 10**5
        result, seconds = timed(solve, [-1, *range(n - 1)])
        self.assertEqual(result, 1)
        self.assertLess(seconds, 1)
        factorial = 1
        for i in range(1, n):
            factorial = factorial * i % (10**9 + 7)
        self.assertEqual(solve([-1] + [0] * (n - 1)), factorial)


if __name__ == "__main__":
    unittest.main()
