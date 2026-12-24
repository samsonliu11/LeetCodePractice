import unittest
from collections import deque

from helpers import load_solution, rng, timed

module = load_solution("1526-minimum-number-of-increments-on-subarrays-to-form-a-target-array.py")
solve = module.Solution().minNumberOperations


def brute(target):
    """Breadth-first search over arrays bounded by the target."""
    start, goal = (0,) * len(target), tuple(target)
    steps, pending = {start: 0}, deque([start])
    while pending:
        state = pending.popleft()
        if state == goal:
            return steps[state]
        for i in range(len(goal)):
            moved = list(state)
            for j in range(i, len(goal)):
                moved[j] += 1
                if moved[j] > goal[j]:
                    break
                after = tuple(moved)
                if after not in steps:
                    steps[after] = steps[state] + 1
                    pending.append(after)


class MinimumNumberOfIncrementsOnSubarraysToFormATargetArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 2, 1]), 3)
        self.assertEqual(solve([3, 1, 1, 2]), 4)
        self.assertEqual(solve([3, 1, 5, 4, 2]), 7)
        self.assertEqual(solve([100000]), 100000)

    def test_random(self):
        random = rng()
        for _ in range(400):
            target = [random.randint(1, 4) for _ in range(random.randint(1, 5))]
            self.assertEqual(solve(target), brute(target), target)

    def test_large(self):
        result, seconds = timed(solve, [1, 40001] * 50000)
        self.assertEqual(result, 1 + 40000 * 50000)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
