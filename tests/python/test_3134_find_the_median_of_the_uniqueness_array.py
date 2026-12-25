import unittest

from helpers import load_solution, rng, timed

module = load_solution("3134-find-the-median-of-the-uniqueness-array.py")
solve = module.Solution().medianOfUniquenessArray


class FindTheMedianOfTheUniquenessArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3]), 1)
        self.assertEqual(solve([3, 4, 3, 4, 5]), 2)
        self.assertEqual(solve([4, 3, 5, 4]), 2)

    def test_random(self):
        random = rng()
        for _ in range(400):
            n = random.randint(1, 12)
            nums = [random.randint(1, random.choice((3, 12))) for _ in range(n)]
            counts = sorted(len(set(nums[i:j])) for i in range(n) for j in range(i + 1, n + 1))
            self.assertEqual(solve(nums), counts[(len(counts) - 1) // 2])

    def test_large(self):
        _, seconds = timed(solve, list(range(1, 100001)))
        self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
