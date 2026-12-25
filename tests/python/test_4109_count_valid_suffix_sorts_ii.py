import unittest

from helpers import load_solution, rng, timed

module = load_solution("4109-count-valid-suffix-sorts-ii.py")
solve = module.Solution().countSuffix


class CountValidSuffixSortsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 2, 3], [2, 2, 3, 2, 1, 3, 2, 2]), [1, 1, 0, 0, 0, 1])
        self.assertEqual(solve([5, 6, 5], [5, 6, 5, 5, 6, 5]), [2, 1, 0, 2])

    def test_random(self):
        random = rng()
        matches = 0
        for _ in range(1500):
            n = random.randint(1, 5)
            nums = [random.randint(1, 3) for _ in range(n)]
            sorts = [nums[:i] + sorted(nums[i:], reverse=True) for i in range(n)]
            target = [x for _ in range(3) for x in random.choice(sorts)]
            target = target[random.randint(0, n):]
            expected = [sorts.count(target[k:k + n]) for k in range(len(target) - n + 1)]
            matches += sum(expected)
            self.assertEqual(solve(nums, target), expected)
        self.assertGreater(matches, 1000)

    def test_large(self):
        result, seconds = timed(solve, [7] * 50000, [7] * 100000)
        self.assertEqual(result, [50000] * 50001)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
