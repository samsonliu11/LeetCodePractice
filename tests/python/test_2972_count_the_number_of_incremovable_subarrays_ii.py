import unittest

from helpers import load_solution, rng

module = load_solution("2972-count-the-number-of-incremovable-subarrays-ii.py")
solve = module.Solution().incremovableSubarrayCount


class CountTheNumberOfIncremovableSubarraysIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4]), 10)
        self.assertEqual(solve([6, 5, 7, 8]), 7)
        self.assertEqual(solve([8, 7, 6, 6]), 3)

    def test_random(self):
        random = rng()
        for _ in range(800):
            n = random.randint(1, 9)
            nums = [random.randint(1, 12) for _ in range(n)]
            if random.random() < 0.5:
                cut = random.randint(0, n)
                nums = sorted(nums[:cut]) + sorted(nums[cut:])
            expected = 0
            for i in range(n):
                for j in range(i + 1, n + 1):
                    rest = nums[:i] + nums[j:]
                    expected += all(a < b for a, b in zip(rest, rest[1:]))
            self.assertEqual(solve(nums), expected)


if __name__ == "__main__":
    unittest.main()
