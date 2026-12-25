import unittest
from itertools import product
from math import prod

from helpers import load_solution, rng, timed

module = load_solution("3539-find-sum-of-array-product-of-magical-sequences.py")
solve = module.Solution().magicalSum


class FindSumOfArrayProductOfMagicalSequencesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(5, 5, [1, 10, 100, 10000, 1000000]), 991600007)
        self.assertEqual(solve(2, 2, [5, 4, 3, 2, 1]), 170)
        self.assertEqual(solve(1, 1, [28]), 28)

    def test_random(self):
        random = rng()
        for _ in range(200):
            n, m = random.randint(1, 5), random.randint(1, 5)
            k = random.randint(1, m)
            nums = [random.randint(1, 9) for _ in range(n)]
            expected = sum(prod(nums[i] for i in seq) for seq in product(range(n), repeat=m)
                           if sum(1 << i for i in seq).bit_count() == k)
            self.assertEqual(solve(m, k, nums), expected)

    def test_large(self):
        for k in (1, 10, 30):
            _, seconds = timed(solve, 30, k, [10**8 - i for i in range(50)])
            self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
