import unittest

from helpers import load_solution, rng

module = load_solution("1713-minimum-operations-to-make-a-subsequence.py")
solve = module.Solution().minOperations


class MinimumOperationsToMakeASubsequenceTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([5, 1, 3], [9, 4, 2, 3, 4]), 2)
        self.assertEqual(solve([6, 4, 8, 1, 3, 2], [4, 7, 6, 2, 3, 8, 6, 1]), 3)

    def test_random(self):
        random = rng()
        for _ in range(500):
            target = random.sample(range(1, 12), random.randint(1, 8))
            arr = [random.randint(1, 11) for _ in range(random.randint(1, 12))]
            common = [0] * (len(target) + 1)
            for x in arr:
                row = [0]
                for i, y in enumerate(target):
                    row.append(common[i] + 1 if x == y else max(row[-1], common[i + 1]))
                common = row
            self.assertEqual(solve(target, arr), len(target) - common[-1])


if __name__ == "__main__":
    unittest.main()
