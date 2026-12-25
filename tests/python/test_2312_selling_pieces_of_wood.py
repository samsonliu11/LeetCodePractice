import unittest
from functools import cache

from helpers import load_solution, rng, timed

module = load_solution("2312-selling-pieces-of-wood.py")
solve = module.Solution().sellingWood


class SellingPiecesOfWoodTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, 5, [[1, 4, 2], [2, 2, 7], [2, 1, 3]]), 19)
        self.assertEqual(solve(4, 6, [[3, 2, 10], [1, 4, 2], [4, 1, 3]]), 32)

    def test_random(self):
        random = rng()
        for _ in range(200):
            m, n = random.randint(1, 6), random.randint(1, 6)
            shapes = random.sample([(h, w) for h in range(1, m + 1) for w in range(1, n + 1)], random.randint(1, m * n))
            prices = [[h, w, random.randint(1, 20)] for h, w in shapes]
            known = {(h, w): p for h, w, p in prices}

            @cache
            def best(h, w):
                return max([known.get((h, w), 0)] + [best(i, w) + best(h - i, w) for i in range(1, h)] +
                           [best(h, i) + best(h, w - i) for i in range(1, w)])

            self.assertEqual(solve(m, n, prices), best(m, n))

    def test_large(self):
        _, seconds = timed(solve, 200, 200, [[1, 1, 1], [3, 7, 25]])
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
