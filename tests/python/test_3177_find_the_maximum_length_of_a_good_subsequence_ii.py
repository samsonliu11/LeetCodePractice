import unittest

from helpers import load_solution, rng

module = load_solution("3177-find-the-maximum-length-of-a-good-subsequence-ii.py")
solve = module.Solution().maximumLength


class FindTheMaximumLengthOfAGoodSubsequenceIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 1, 1, 3], 2), 4)
        self.assertEqual(solve([1, 2, 3, 4, 5, 1], 0), 2)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 9)
            nums, k = [random.randint(1, 4) for _ in range(n)], random.randint(0, 4)
            best = 0
            for mask in range(1, 1 << n):
                part = [x for i, x in enumerate(nums) if mask >> i & 1]
                if sum(a != b for a, b in zip(part, part[1:])) <= k:
                    best = max(best, len(part))
            self.assertEqual(solve(nums, k), best)


if __name__ == "__main__":
    unittest.main()
