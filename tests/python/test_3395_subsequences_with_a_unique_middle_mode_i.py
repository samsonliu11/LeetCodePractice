import unittest
from collections import Counter
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("3395-subsequences-with-a-unique-middle-mode-i.py")
solve = module.Solution().subsequencesWithMiddleMode


class SubsequencesWithAUniqueMiddleModeITest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 1, 1, 1, 1, 1]), 6)
        self.assertEqual(solve([1, 2, 2, 3, 3, 4]), 4)
        self.assertEqual(solve([0, 1, 2, 3, 4, 5, 6, 7, 8]), 0)

    def test_random(self):
        random = rng()
        for _ in range(300):
            top = random.randint(1, 6)
            nums = [random.randint(-top, top) for _ in range(random.randint(5, 10))]
            expected = 0
            for part in combinations(nums, 5):
                counts = Counter(part)
                most = max(counts.values())
                expected += [x for x in counts if counts[x] == most] == [part[2]]
            self.assertEqual(solve(nums), expected)

    def test_large(self):
        _, seconds = timed(solve, [i % 40 for i in range(1000)])
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
