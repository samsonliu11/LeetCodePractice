import unittest

from helpers import load_solution, rng, timed

module = load_solution("3049-earliest-second-to-mark-indices-ii.py")
solve = module.Solution().earliestSecondToMarkIndices


def brute(nums, changes):
    """All reachable (values, marked) states second by second; resets only ever go to 0."""
    n = len(nums)
    states = {(tuple(nums), 0)}
    for second, target in enumerate(changes, 1):
        following = set(states)
        for values, marked in states:
            following.add((values[:target - 1] + (0,) + values[target:], marked))
            for i, value in enumerate(values):
                if value:
                    following.add((values[:i] + (value - 1,) + values[i + 1:], marked))
                else:
                    following.add((values, marked | 1 << i))
        states = following
        if any(marked == (1 << n) - 1 for _, marked in states):
            return second
    return -1


class EarliestSecondToMarkIndicesIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 2, 3], [1, 3, 2, 2, 2, 2, 3]), 6)
        self.assertEqual(solve([0, 0, 1, 2], [1, 2, 1, 2, 1, 2, 1, 2]), 7)
        self.assertEqual(solve([1, 2, 3], [1, 2, 3]), -1)

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(1, 3)
            nums = [random.randint(0, 4) for _ in range(n)]
            changes = [random.randint(1, n) for _ in range(random.randint(1, 8))]
            self.assertEqual(solve(nums, changes), brute(nums, changes), (nums, changes))

    def test_large(self):
        random = rng()
        nums = [random.randint(0, 10**9) for _ in range(2000)]
        changes = [random.randint(1, 2000) for _ in range(5000)]
        result, seconds = timed(solve, nums, changes)
        self.assertTrue(result == -1 or 2000 <= result <= 5000)
        self.assertLess(seconds, 2)
        self.assertEqual(solve([10**9] * 2500, list(range(1, 2501)) * 2), 5000)


if __name__ == "__main__":
    unittest.main()
