import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("1803-count-pairs-with-xor-in-a-range.py")
solve = module.Solution().countPairs


def brute(nums, low, high):
    return sum(low <= a ^ b <= high for a, b in combinations(nums, 2))


class CountPairsWithXorInARangeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 4, 2, 7], 2, 6), 6)
        self.assertEqual(solve([9, 8, 4, 2, 1], 5, 14), 8)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            top = random.choice((7, 40, 20000))
            nums = [random.randint(1, top) for _ in range(random.randint(1, 12))]
            low, high = sorted(random.randint(1, top) for _ in range(2))
            self.assertEqual(solve(nums, low, high), brute(nums, low, high), (nums, low, high))

    def test_large(self):
        n = 2 * 10**4
        result, seconds = timed(solve, list(range(1, n + 1)), 1, n)
        self.assertGreater(result, 0)
        self.assertLess(seconds, 2)
        self.assertEqual(solve([1, 2] * (n // 2), 3, 3), (n // 2) ** 2)


if __name__ == "__main__":
    unittest.main()
