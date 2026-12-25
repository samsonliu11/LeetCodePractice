import unittest

from helpers import load_solution, rng

module = load_solution("3892-minimum-operations-to-achieve-at-least-k-peaks.py")
solve = module.Solution().minOperations


class MinimumOperationsToAchieveAtLeastKPeaksTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 1, 2], 1), 1)
        self.assertEqual(solve([4, 5, 3, 6], 2), 0)
        self.assertEqual(solve([3, 7, 3], 2), -1)

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(2, 10)
            nums = [random.randint(-5, 5) for _ in range(n)]
            k = random.randint(0, n // 2 + 1)
            best = -1
            for mask in range(1 << n):
                peaks = [i for i in range(n) if mask >> i & 1]
                if len(peaks) != k or any(mask >> (i + 1) % n & 1 for i in peaks):
                    continue
                total = sum(max(0, max(nums[i - 1], nums[(i + 1) % n]) + 1 - nums[i]) for i in peaks)
                best = total if best < 0 else min(best, total)
            self.assertEqual(solve(nums, k), best)


if __name__ == "__main__":
    unittest.main()
