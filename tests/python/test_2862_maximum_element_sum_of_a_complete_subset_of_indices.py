import unittest
from math import isqrt

from helpers import load_solution, rng

module = load_solution("2862-maximum-element-sum-of-a-complete-subset-of-indices.py")
solve = module.Solution().maximumSum


class MaximumElementSumOfACompleteSubsetOfIndicesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([8, 7, 3, 5, 7, 2, 4, 9]), 16)
        self.assertEqual(solve([8, 10, 3, 8, 1, 13, 7, 9, 4]), 20)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(1, 40)
            nums = [random.randint(1, 50) for _ in range(n)]
            groups = {}
            for i in range(1, n + 1):
                # Being a square product is an equivalence, so compare with one member.
                key = next((j for j in groups if isqrt(i * j) ** 2 == i * j), i)
                groups[key] = groups.get(key, 0) + nums[i - 1]
            self.assertEqual(solve(nums), max(groups.values()))


if __name__ == "__main__":
    unittest.main()
