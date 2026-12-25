import unittest
from functools import cache

from helpers import load_solution, rng

module = load_solution("2366-minimum-replacements-to-sort-the-array.py")
solve = module.Solution().minimumReplacement


class MinimumReplacementsToSortTheArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 9, 3]), 2)
        self.assertEqual(solve([1, 2, 3, 4, 5]), 0)

    def test_random(self):
        random = rng()

        @cache
        def splits(x, low):
            # Non-decreasing parts of x from low on, as (number of parts, largest part).
            found = {(1, x)} if x >= low else set()
            for first in range(low, x // 2 + 1):
                found |= {(count + 1, last) for count, last in splits(x - first, first)}
            return found

        for _ in range(300):
            nums = [random.randint(1, 9) for _ in range(random.randint(1, 5))]
            states = {1: 0}
            for x in nums:
                following = {}
                for low, cost in states.items():
                    for count, last in splits(x, low):
                        following[last] = min(following.get(last, 10**9), cost + count - 1)
                states = following
            self.assertEqual(solve(nums), min(states.values()))


if __name__ == "__main__":
    unittest.main()
