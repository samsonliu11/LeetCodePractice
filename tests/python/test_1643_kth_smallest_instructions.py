import unittest
from itertools import combinations
from math import comb

from helpers import load_solution

module = load_solution("1643-kth-smallest-instructions.py")
solve = module.Solution().kthSmallestPath


class KthSmallestInstructionsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 3], 1), 'HHHVV')
        self.assertEqual(solve([2, 3], 2), 'HHVHV')
        self.assertEqual(solve([2, 3], 3), 'HHVVH')

    def test_all_small(self):
        for down in range(1, 5):
            for right in range(1, 5):
                size = down + right
                paths = sorted("".join("V" if i in chosen else "H" for i in range(size))
                               for chosen in combinations(range(size), down))
                for k, path in enumerate(paths, 1):
                    self.assertEqual(solve([down, right], k), path)

    def test_large(self):
        self.assertEqual(solve([15, 15], comb(30, 15)), "V" * 15 + "H" * 15)
        self.assertEqual(solve([15, 15], 1), "H" * 15 + "V" * 15)


if __name__ == "__main__":
    unittest.main()
