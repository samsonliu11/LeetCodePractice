import unittest

from helpers import load_solution, rng

module = load_solution("2111-minimum-operations-to-make-the-array-k-increasing.py")
solve = module.Solution().kIncreasing


class MinimumOperationsToMakeTheArrayKIncreasingTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([5, 4, 3, 2, 1], 1), 4)
        self.assertEqual(solve([4, 1, 5, 2, 6, 2], 2), 0)
        self.assertEqual(solve([4, 1, 5, 2, 6, 2], 3), 2)

    def test_random(self):
        random = rng()
        for _ in range(400):
            n = random.randint(1, 10)
            arr, k = [random.randint(1, n) for _ in range(n)], random.randint(1, n)
            expected = 0
            for start in range(k):
                # least[v]: changes so far with the last value equal to v.
                least = [0] * (n + 1)
                for x in arr[start::k]:
                    least = [min(least[1:v + 1] if v else [0]) + (v != x) for v in range(n + 1)]
                expected += min(least[1:])
            self.assertEqual(solve(arr, k), expected)


if __name__ == "__main__":
    unittest.main()
