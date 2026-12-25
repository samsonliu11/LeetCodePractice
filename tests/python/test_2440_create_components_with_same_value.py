import unittest

from helpers import load_solution, rng, timed

module = load_solution("2440-create-components-with-same-value.py")
solve = module.Solution().componentValue


class CreateComponentsWithSameValueTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([6, 2, 2, 2, 6], [[0, 1], [1, 2], [1, 3], [3, 4]]), 2)
        self.assertEqual(solve([2], []), 0)

    def test_random(self):
        random = rng()
        positive = 0
        for _ in range(500):
            n = random.randint(1, 9)
            nums = [random.randint(1, random.choice((1, 2, 4))) for _ in range(n)]
            edges = [[random.randrange(v), v] for v in range(1, n)]
            expected = 0
            for cut in range(1 << (n - 1)):
                group = list(range(n))
                for i, (u, v) in enumerate(edges):
                    # Parents come first, so labels pass down in order.
                    if not cut >> i & 1:
                        group[v] = group[u]
                values = {}
                for g, x in zip(group, nums):
                    values[g] = values.get(g, 0) + x
                if len(set(values.values())) == 1:
                    expected = max(expected, cut.bit_count())
            positive += expected > 0
            self.assertEqual(solve(nums, edges), expected)
        self.assertGreater(positive, 100)

    def test_large(self):
        n = 20000
        result, seconds = timed(solve, [1] * n, [[i, i + 1] for i in range(n - 1)])
        self.assertEqual(result, n - 1)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
