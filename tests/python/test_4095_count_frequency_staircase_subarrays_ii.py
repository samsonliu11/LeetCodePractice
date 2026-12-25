import unittest

from helpers import load_solution, rng, timed

module = load_solution("4095-count-frequency-staircase-subarrays-ii.py")
solve = module.Solution().countStaircase


class CountFrequencyStaircaseSubarraysIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([5, 8, 8, 2, 2, 2]), 9)
        self.assertEqual(solve([6, 6, 9, 9]), 5)
        self.assertEqual(solve([2, 3, 4, 4, 3, 4]), 8)

    def test_random(self):
        random = rng()

        def staircase(part):
            counts = {}
            for x in part:
                counts[x] = counts.get(x, 0) + 1
            return list(counts.values()) == list(range(1, len(counts) + 1))

        for _ in range(500):
            n = random.randint(1, 16)
            nums = [random.randint(1, random.choice((2, 4, 6))) for _ in range(n)]
            if random.random() < 0.3:
                nums = [c for c in range(1, 6) for _ in range(c)][random.randint(0, 3):]
            n = len(nums)
            expected = sum(staircase(nums[i:j]) for i in range(n) for j in range(i + 1, n + 1))
            self.assertEqual(solve(nums), expected)

    def test_large(self):
        stairs = [c for c in range(1, 316) for _ in range(c)]
        for nums in (stairs, [i % 1000 for i in range(50000)], [i // 2 % 700 for i in range(50000)], [1] * 50000):
            _, seconds = timed(solve, nums)
            self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
