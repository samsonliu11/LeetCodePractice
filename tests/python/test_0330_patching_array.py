import unittest
from itertools import combinations_with_replacement

from helpers import load_solution, rng, timed

module = load_solution("0330-patching-array.py")
solve = module.Solution().minPatches


def covers(numbers, n):
    sums = 1
    for x in numbers:
        sums |= sums << x
    return all(sums >> v & 1 for v in range(1, n + 1))


def brute(nums, n):
    count = 0
    while not any(covers([*nums, *extra], n)
                  for extra in combinations_with_replacement(range(1, n + 1), count)):
        count += 1
    return count


class PatchingArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3], 6), 1)
        self.assertEqual(solve([1, 5, 10], 20), 2)
        self.assertEqual(solve([1, 2, 2], 5), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 14)
            nums = sorted(random.randint(1, 12) for _ in range(random.randint(1, 4)))
            self.assertEqual(solve(nums, n), brute(nums, n), (nums, n))

    def test_large(self):
        self.assertEqual(solve([10**4], 2**31 - 1), 31)
        result, seconds = timed(solve, [1] * 1000, 2**31 - 1)
        self.assertEqual(result, 22)
        self.assertLess(seconds, 0.1)


if __name__ == "__main__":
    unittest.main()
