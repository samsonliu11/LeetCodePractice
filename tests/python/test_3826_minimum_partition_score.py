import unittest

from helpers import load_solution, rng, timed

module = load_solution("3826-minimum-partition-score.py")
solve = module.Solution().minPartitionScore


class MinimumPartitionScoreTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([5, 1, 2, 1], 2), 25)
        self.assertEqual(solve([1, 2, 3, 4], 1), 55)
        self.assertEqual(solve([1, 1, 1], 3), 3)

    def test_random(self):
        random = rng()
        for _ in range(150):
            n = random.randint(1, 9)
            nums = [random.randint(1, 9) for _ in range(n)]
            best = [10**9] * (n + 1)
            for cuts in range(1 << (n - 1)):
                parts = [nums[0]]
                for i in range(1, n):
                    if cuts >> (i - 1) & 1:
                        parts.append(nums[i])
                    else:
                        parts[-1] += nums[i]
                best[len(parts)] = min(best[len(parts)], sum(s * (s + 1) // 2 for s in parts))
            for k in range(1, n + 1):
                self.assertEqual(solve(nums, k), best[k])

    def test_large(self):
        random = rng()
        _, seconds = timed(solve, [random.randint(1, 10**4) for _ in range(1000)], 300)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
