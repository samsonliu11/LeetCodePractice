import unittest

from helpers import load_solution, rng

module = load_solution("3748-count-stable-subarrays.py")
solve = module.Solution().countStableSubarrays


class CountStableSubarraysTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 1, 2], [[0, 1], [1, 2], [0, 2]]), [2, 3, 4])
        self.assertEqual(solve([2, 2], [[0, 1], [0, 0]]), [3, 1])

    def test_random(self):
        random = rng()
        for _ in range(400):
            n = random.randint(1, 12)
            nums = [random.randint(1, 6) for _ in range(n)]
            queries = [sorted((random.randrange(n), random.randrange(n))) for _ in range(8)]
            expected = [sum(nums[i:j] == sorted(nums[i:j]) for i in range(l, r + 1) for j in range(i + 1, r + 2))
                        for l, r in queries]
            self.assertEqual(solve(nums, queries), expected)


if __name__ == "__main__":
    unittest.main()
