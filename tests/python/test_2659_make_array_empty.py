import unittest
from collections import deque

from helpers import load_solution, rng, timed

module = load_solution("2659-make-array-empty.py")
solve = module.Solution().countOperationsToEmptyArray


def brute(nums):
    queue, operations = deque(nums), 0
    while queue:
        if queue[0] == min(queue):
            queue.popleft()
        else:
            queue.rotate(-1)
        operations += 1
    return operations


class MakeArrayEmptyTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 4, -1]), 5)
        self.assertEqual(solve([1, 2, 4, 3]), 5)
        self.assertEqual(solve([1, 2, 3]), 3)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            nums = random.sample(range(-20, 20), random.randint(1, 10))
            self.assertEqual(solve(nums), brute(nums))

    def test_large(self):
        n = 10**5
        result, seconds = timed(solve, list(range(n, 0, -1)))
        self.assertEqual(result, n * (n + 1) // 2)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
