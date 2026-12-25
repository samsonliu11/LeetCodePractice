import unittest

from helpers import load_solution, rng, timed

module = load_solution("4128-weighted-range-sum-queries.py")
solve = module.Solution().rangeWeightedSum


class WeightedRangeSumQueriesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4, 5], [[2, 0, 2], [1, 2, 6], [2, 1, 3], [2, 3, 4]]), [14, 26, 14])
        self.assertEqual(solve([10, 20], [[1, 0, 5], [1, 1, 15]]), [])
        self.assertEqual(solve([2, 3, 3, 6], [[2, 0, 3], [2, 3, 3], [1, 3, 4], [2, 0, 3], [2, 1, 3]]), [41, 6, 33, 21])

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(1, 12)
            nums = [random.randint(1, 50) for _ in range(n)]
            now, queries, expected = nums[:], [], []
            for _ in range(12):
                if random.random() < 0.5:
                    index, value = random.randrange(n), random.randint(1, 50)
                    now[index] = value
                    queries.append([1, index, value])
                else:
                    left, right = sorted((random.randrange(n), random.randrange(n)))
                    queries.append([2, left, right])
                    expected.append(sum(w * x for w, x in enumerate(now[left:right + 1], 1)))
            self.assertEqual(solve(nums, queries), expected)

    def test_large(self):
        n = 100000
        queries = [[1, i, 99999] if i % 2 else [2, 0, n - 1] for i in range(n)]
        result, seconds = timed(solve, [100000] * n, queries)
        self.assertEqual(result[0], 100000 * n * (n + 1) // 2)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
