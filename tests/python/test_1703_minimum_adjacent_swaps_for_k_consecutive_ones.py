import unittest

from helpers import load_solution, rng, timed

module = load_solution("1703-minimum-adjacent-swaps-for-k-consecutive-ones.py")
solve = module.Solution().minMoves


def brute(nums, k):
    ones = [i for i, num in enumerate(nums) if num]
    return min(sum(abs(at - (left + j)) for j, at in enumerate(ones[start:start + k]))
               for start in range(len(ones) - k + 1) for left in range(len(nums) - k + 1))


def search(nums, k):
    level, seen, moves = {tuple(nums)}, {tuple(nums)}, 0
    while not any((1,) * k == s[i:i + k] for s in level for i in range(len(s))):
        level = {s[:i] + (s[i + 1], s[i]) + s[i + 2:] for s in level for i in range(len(s) - 1)} - seen
        seen |= level
        moves += 1
    return moves


class MinimumAdjacentSwapsForKConsecutiveOnesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 0, 0, 1, 0, 1], 2), 1)
        self.assertEqual(solve([1, 0, 0, 0, 0, 0, 1, 1], 3), 5)
        self.assertEqual(solve([1, 1, 0, 1], 2), 0)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            nums = [random.randint(0, 1) for _ in range(random.randint(1, 14))]
            nums[random.randrange(len(nums))] = 1
            k = random.randint(1, sum(nums))
            self.assertEqual(solve(nums, k), brute(nums, k), (nums, k))
            if len(nums) <= 8:
                self.assertEqual(solve(nums, k), search(nums, k), (nums, k))

    def test_large(self):
        nums = [1, 0] * (5 * 10**4)
        for k in (1, 25000, 50000):
            result, seconds = timed(solve, nums, k)
            self.assertEqual(result, k * k // 4)
            self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
