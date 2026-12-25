import unittest
from itertools import product

from helpers import load_solution, rng

module = load_solution("2585-number-of-ways-to-earn-points.py")
solve = module.Solution().waysToReachTarget


class NumberOfWaysToEarnPointsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(6, [[6, 1], [3, 2], [2, 3]]), 7)
        self.assertEqual(solve(5, [[50, 1], [50, 2], [50, 5]]), 4)
        self.assertEqual(solve(18, [[6, 1], [3, 2], [2, 3]]), 1)

    def test_random(self):
        random = rng()
        for _ in range(300):
            types = [[random.randint(1, 5), random.randint(1, 6)] for _ in range(random.randint(1, 4))]
            target = random.randint(1, 30)
            expected = sum(sum(k * marks for k, (_, marks) in zip(pick, types)) == target
                           for pick in product(*(range(count + 1) for count, _ in types)))
            self.assertEqual(solve(target, types), expected)


if __name__ == "__main__":
    unittest.main()
