import unittest

from helpers import load_solution, rng, timed

module = load_solution("0798-smallest-rotation-with-highest-score.py")
solve = module.Solution().bestRotation


def brute(nums):
    scores = [sum(x <= i for i, x in enumerate(nums[k:] + nums[:k])) for k in range(len(nums))]
    return scores.index(max(scores))


class SmallestRotationWithHighestScoreTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 3, 1, 4, 0]), 3)
        self.assertEqual(solve([1, 3, 0, 2, 4]), 0)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            n = random.randint(1, 10)
            nums = [random.randrange(n) for _ in range(n)]
            self.assertEqual(solve(nums), brute(nums), nums)

    def test_large(self):
        n = 10**5
        result, seconds = timed(solve, [0] * n)
        self.assertEqual(result, 0)
        self.assertLess(seconds, 1)
        self.assertEqual(solve([(i + 5) % n for i in range(n)]), n - 5)


if __name__ == "__main__":
    unittest.main()
