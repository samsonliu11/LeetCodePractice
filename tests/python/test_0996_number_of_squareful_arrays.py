import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("0996-number-of-squareful-arrays.py")
solve = module.Solution().numSquarefulPerms


def brute(nums):
    return sum(all(round((a + b) ** 0.5) ** 2 == a + b for a, b in zip(p, p[1:]))
               for p in set(permutations(nums)))


class NumberOfSquarefulArraysTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 17, 8]), 2)
        self.assertEqual(solve([2, 2, 2]), 1)

    def test_random(self):
        random = rng()
        for _ in range(300):
            pool = random.choice(([1, 8, 17], [0, 1, 3, 6, 10, 15], [2, 2, 7, 18]))
            nums = [random.choice(pool) for _ in range(random.randint(1, 6))]
            self.assertEqual(solve(nums), brute(nums), nums)

    def test_large(self):
        result, seconds = timed(solve, [2] * 12)
        self.assertEqual(result, 1)
        self.assertLess(seconds, 3)
        self.assertEqual(solve([10**9] * 2), 0)


if __name__ == "__main__":
    unittest.main()
