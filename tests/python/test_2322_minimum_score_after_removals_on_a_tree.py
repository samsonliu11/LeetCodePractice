import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("2322-minimum-score-after-removals-on-a-tree.py")
solve = module.Solution().minimumScore


def brute(nums, edges):
    best = float("inf")
    for cut in combinations(range(len(edges)), 2):
        label = list(range(len(nums)))
        for _ in nums:
            for i, (a, b) in enumerate(edges):
                if i not in cut:
                    label[a] = label[b] = min(label[a], label[b])
        parts = {}
        for v, group in enumerate(label):
            parts[group] = parts.get(group, 0) ^ nums[v]
        best = min(best, max(parts.values()) - min(parts.values()))
    return best


def random_tree(random, n, reach):
    names = random.sample(range(n), n)
    return [[names[v], names[random.randint(max(0, v - reach), v - 1)]] for v in range(1, n)]


class MinimumScoreAfterRemovalsOnATreeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 5, 5, 4, 11], [[0, 1], [1, 2], [1, 3], [3, 4]]), 9)
        self.assertEqual(solve([5, 5, 2, 4, 4, 2], [[0, 1], [1, 2], [5, 2], [4, 3], [1, 3]]), 0)

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(3, 8)
            edges = random_tree(random, n, random.randint(1, 8))
            nums = [random.randint(1, 60) for _ in range(n)]
            self.assertEqual(solve(nums, edges), brute(nums, edges))

    def test_large(self):
        random = rng()
        nums = [random.randint(1, 10**8) for _ in range(1000)]
        for reach in (1, 1000):
            result, seconds = timed(solve, nums, random_tree(random, 1000, reach))
            self.assertGreaterEqual(result, 0)
            self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
