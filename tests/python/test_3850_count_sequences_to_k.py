import unittest
from fractions import Fraction
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("3850-count-sequences-to-k.py")
solve = module.Solution().countSequences


class CountSequencesToKTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 3, 2], 6), 2)
        self.assertEqual(solve([4, 6, 3], 2), 2)
        self.assertEqual(solve([1, 5], 1), 3)

    def test_random(self):
        random = rng()
        for _ in range(200):
            nums = [random.randint(1, 6) for _ in range(random.randint(1, 6))]
            values = []
            for powers in product((-1, 0, 1), repeat=len(nums)):
                value = Fraction(1)
                for x, power in zip(nums, powers):
                    value *= Fraction(x) ** power
                values.append(value)
            k = random.choice([int(v) for v in values if v.denominator == 1] + [7, 14])
            self.assertEqual(solve(nums, k), values.count(k))

    def test_large(self):
        _, seconds = timed(solve, [6, 4, 5, 3, 2] * 3 + [6] * 4, 1)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
