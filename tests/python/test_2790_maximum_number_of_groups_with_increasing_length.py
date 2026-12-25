import unittest

from helpers import load_solution, rng

module = load_solution("2790-maximum-number-of-groups-with-increasing-length.py")
solve = module.Solution().maxIncreasingGroups


class MaximumNumberOfGroupsWithIncreasingLengthTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 5]), 3)
        self.assertEqual(solve([2, 1, 2]), 2)
        self.assertEqual(solve([1, 1]), 1)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            limits = [random.randint(1, 6) for _ in range(random.randint(1, 7))]
            expected = 0
            for groups in range(1, len(limits) + 1):
                # Serve the largest group first with the numbers that have most uses left.
                left, good = limits[:], True
                for size in range(groups, 0, -1):
                    left.sort(reverse=True)
                    good = good and left[size - 1] > 0
                    left[:size] = [x - 1 for x in left[:size]]
                if good:
                    expected = groups
            self.assertEqual(solve(limits), expected)


if __name__ == "__main__":
    unittest.main()
