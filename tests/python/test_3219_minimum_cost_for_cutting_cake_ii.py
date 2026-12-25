import unittest

from helpers import load_solution, rng

module = load_solution("3219-minimum-cost-for-cutting-cake-ii.py")
solve = module.Solution().minimumCost


class MinimumCostForCuttingCakeIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, 2, [1, 3], [5]), 13)
        self.assertEqual(solve(2, 2, [7], [4]), 15)

    def test_random(self):
        random = rng()

        def cut(a, b):
            options = [x + cut(a[:i], b) + cut(a[i + 1:], b) for i, x in enumerate(a)]
            options += [x + cut(a, b[:i]) + cut(a, b[i + 1:]) for i, x in enumerate(b)]
            return min(options, default=0)

        for _ in range(300):
            a, b = ([random.randint(1, 9) for _ in range(random.randint(0, 3))] for _ in range(2))
            self.assertEqual(solve(len(a) + 1, len(b) + 1, a, b), cut(a, b))


if __name__ == "__main__":
    unittest.main()
