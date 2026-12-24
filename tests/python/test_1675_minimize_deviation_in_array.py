import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("1675-minimize-deviation-in-array.py")
solve = module.Solution().minimumDeviation


def brute(nums):
    def reachable(num):
        if num % 2:
            return [num, 2 * num]
        values = [num]
        while values[-1] % 2 == 0:
            values.append(values[-1] // 2)
        return values
    return min(max(choice) - min(choice) for choice in product(*map(reachable, nums)))


class MinimizeDeviationInArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4]), 1)
        self.assertEqual(solve([4, 1, 5, 20, 3]), 3)
        self.assertEqual(solve([2, 10, 8]), 3)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            limit = random.choice((8, 64, 10**9))
            nums = [random.randint(1, limit) for _ in range(random.randint(2, 5))]
            self.assertEqual(solve(nums), brute(nums), nums)

    def test_large(self):
        # Powers of two maximize the number of halvings.
        result, seconds = timed(solve, [2**29] * 49999 + [1])
        self.assertEqual(result, 0)
        self.assertLess(seconds, 5)
        # Distinct multiples of a large power of two need the most replacements.
        distinct = [i << 14 for i in range(11036, 61036)]
        self.assertLess(timed(solve, distinct)[1], 5)


if __name__ == "__main__":
    unittest.main()
