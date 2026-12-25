import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("1665-minimum-initial-energy-to-finish-tasks.py")
solve = module.Solution().minimumEffort


def brute(tasks):
    def works(order, energy):
        for actual, minimum in order:
            if energy < minimum:
                return False
            energy -= actual
        return True

    orders = list(permutations(tasks))
    energy = 0
    while not any(works(order, energy) for order in orders):
        energy += 1
    return energy


class MinimumInitialEnergyToFinishTasksTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2], [2, 4], [4, 8]]), 8)
        self.assertEqual(solve([[1, 3], [2, 4], [10, 11], [10, 12], [8, 9]]), 32)
        self.assertEqual(solve([[1, 7], [2, 8], [3, 9], [4, 10], [5, 11], [6, 12]]), 27)

    def test_random(self):
        random = rng()
        for _ in range(300):
            tasks = []
            for _ in range(random.randint(1, 5)):
                actual = random.randint(1, 6)
                tasks.append([actual, random.randint(actual, 9)])
            self.assertEqual(solve(tasks), brute(tasks), tasks)

    def test_large(self):
        result, seconds = timed(solve, [[10**4, 10**4]] * 10**5)
        self.assertEqual(result, 10**9)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
