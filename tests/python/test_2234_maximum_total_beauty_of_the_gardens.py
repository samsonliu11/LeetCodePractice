import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("2234-maximum-total-beauty-of-the-gardens.py")
solve = module.Solution().maximumBeauty


class MaximumTotalBeautyOfTheGardensTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 1, 1], 7, 6, 12, 1), 14)
        self.assertEqual(solve([2, 4, 5, 3], 10, 5, 2, 6), 30)

    def test_random(self):
        random = rng()
        for _ in range(500):
            flowers = [random.randint(1, 6) for _ in range(random.randint(1, 4))]
            new, target = random.randint(1, 12), random.randint(1, 6)
            full, partial = random.randint(1, 9), random.randint(1, 9)
            best = 0
            for sizes in product(*(range(x, max(x, target) + 1) for x in flowers)):
                if sum(sizes) - sum(flowers) <= new:
                    low = [x for x in sizes if x < target]
                    best = max(best, (len(sizes) - len(low)) * full + min(low, default=0) * partial)
            self.assertEqual(solve(flowers, new, target, full, partial), best)

    def test_large(self):
        _, seconds = timed(solve, list(range(1, 100001)), 10**9, 100000, 5, 7)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
