import unittest
from fractions import Fraction

from helpers import load_solution

module = load_solution("0964-least-operators-to-express-number.py")
solve = module.Solution().leastOpsExpressTarget


class LeastOperatorsToExpressNumberTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, 19), 5)
        self.assertEqual(solve(5, 501), 8)
        self.assertEqual(solve(100, 100000000), 3)

    def test_small_expressions(self):
        for x in (2, 3, 4, 7):
            # terms[k]: products and quotients with k operators; reach[k]: whole expressions.
            terms = [{Fraction(x)}]
            for _ in range(7):
                terms.append({v * x for v in terms[-1]} | {v / x for v in terms[-1]})
            reach = [set(t) for t in terms]
            for k in range(1, 8):
                for last in range(k):
                    for v in reach[k - 1 - last]:
                        for t in terms[last]:
                            reach[k] |= {v + t, v - t}
            for target in range(1, 260):
                expected = next((k for k in range(8) if target in reach[k]), None)
                if expected is None:
                    self.assertGreater(solve(x, target), 7)
                else:
                    self.assertEqual(solve(x, target), expected)


if __name__ == "__main__":
    unittest.main()
