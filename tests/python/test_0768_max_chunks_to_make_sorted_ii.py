import unittest

from helpers import load_solution, rng

module = load_solution("0768-max-chunks-to-make-sorted-ii.py")
solve = module.Solution().maxChunksToSorted


def brute(arr):
    n, goal, best = len(arr), sorted(arr), 1
    for cuts in range(1 << (n - 1)):
        merged, start = [], 0
        for i in range(1, n + 1):
            if i == n or cuts >> (i - 1) & 1:
                merged += sorted(arr[start:i])
                start = i
        if merged == goal:
            best = max(best, bin(cuts).count("1") + 1)
    return best


class MaxChunksToMakeSortedIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([5, 4, 3, 2, 1]), 1)
        self.assertEqual(solve([2, 1, 3, 4, 4]), 4)

    def test_random(self):
        random = rng()
        for _ in range(600):
            arr = [random.randint(0, 6) for _ in range(random.randint(1, 8))]
            self.assertEqual(solve(arr), brute(arr), arr)

    def test_large(self):
        self.assertEqual(solve(list(range(2000))), 2000)
        self.assertEqual(solve(list(range(2000, 0, -1))), 1)
        self.assertEqual(solve([5] * 2000), 2000)


if __name__ == "__main__":
    unittest.main()
