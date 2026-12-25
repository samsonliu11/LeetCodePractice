import unittest
from itertools import permutations

from helpers import load_solution, rng

module = load_solution("1402-reducing-dishes.py")
solve = module.Solution().maxSatisfaction


def brute(satisfaction):
    return max(sum(t * level for t, level in enumerate(order, 1))
               for size in range(len(satisfaction) + 1)
               for order in permutations(satisfaction, size))


class ReducingDishesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([-1, -8, 0, 5, -7]), 14)
        self.assertEqual(solve([4, 3, 2]), 20)
        self.assertEqual(solve([-1, -4, -5]), 0)

    def test_random(self):
        random = rng()
        for _ in range(300):
            levels = [random.randint(-9, 9) for _ in range(random.randint(1, 6))]
            self.assertEqual(solve(levels), brute(levels), levels)

    def test_large(self):
        self.assertEqual(solve([1000] * 500), 1000 * 500 * 501 // 2)
        self.assertEqual(solve([-1000] * 500), 0)


if __name__ == "__main__":
    unittest.main()
