import unittest

from helpers import load_solution, rng, timed

module = load_solution("3939-count-non-adjacent-subsets-in-a-rooted-tree.py")
solve = module.Solution().countValidSubsets


class CountNonAdjacentSubsetsInARootedTreeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([-1, 0, 1], [1, 2, 3], 3), 1)
        self.assertEqual(solve([-1, 0, 0, 0], [2, 1, 2, 1], 3), 2)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n, k = random.randint(1, 9), random.randint(1, 7)
            parent = [-1] + [random.randrange(v) for v in range(1, n)]
            nums = [random.randint(1, 20) for _ in range(n)]
            expected = 0
            for mask in range(1, 1 << n):
                chosen = [v for v in range(n) if mask >> v & 1]
                expected += (sum(nums[v] for v in chosen) % k == 0
                             and not any(v and mask >> parent[v] & 1 for v in chosen))
            self.assertEqual(solve(parent, nums, k), expected)

    def test_large(self):
        # A star without its centre has 2^999 - 1 usable subsets; the centre alone adds one.
        self.assertEqual(solve([-1] + [0] * 999, [1] * 1000, 1), pow(2, 999, 10**9 + 7))
        random = rng(1)
        nums = [random.randint(1, 10**9) for _ in range(1000)]
        _, seconds = timed(solve, list(range(-1, 999)), nums, 100)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
