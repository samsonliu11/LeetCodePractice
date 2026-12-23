import unittest
from collections import Counter

from helpers import load_solution, rng, timed

module = load_solution("0347-top-k-frequent-elements.py")
solve = module.Solution().topKFrequent


class TopKFrequentElementsTest(unittest.TestCase):
    def test_examples(self):
        self.assertCountEqual(solve([1, 1, 1, 2, 2, 3], 2), [1, 2])
        self.assertCountEqual(solve([1], 1), [1])
        self.assertCountEqual(solve([1, 2, 1, 2, 1, 2, 3, 1, 3, 2], 2), [1, 2])

    def test_random(self):
        random = rng()
        checked = 0
        while checked < 2000:
            nums = [random.randint(-4, 4) for _ in range(random.randint(1, 20))]
            ranked = Counter(nums).most_common()
            k = random.randint(1, len(ranked))
            # The answer must be unique, as the statement guarantees.
            if k < len(ranked) and ranked[k - 1][1] == ranked[k][1]:
                continue
            checked += 1
            self.assertCountEqual(solve(nums, k), [value for value, _ in ranked[:k]])

    def test_large(self):
        nums = [i % 20001 - 10000 for i in range(100000)]
        result, seconds = timed(solve, nums, 20001)
        self.assertCountEqual(result, range(-10000, 10001))
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
