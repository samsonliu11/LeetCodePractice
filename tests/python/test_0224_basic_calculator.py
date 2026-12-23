import unittest

from helpers import load_solution, rng, timed

module = load_solution("0224-basic-calculator.py")
solve = module.Solution().calculate


def random_expression(random, depth):
    parts = []
    for i in range(random.randint(1, 4)):
        if i:
            parts.append(random.choice("+-"))
        elif random.random() < 0.3:
            parts.append("-")
        if depth and random.random() < 0.4:
            parts.append("(" + random_expression(random, depth - 1) + ")")
        else:
            parts.append(str(random.randint(0, 120)))
    return "".join(part + " " * random.randint(0, 2) for part in parts)


class BasicCalculatorTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve("1 + 1"), 2)
        self.assertEqual(solve(" 2-1 + 2 "), 3)
        self.assertEqual(solve("(1+(4+5+2)-3)+(6+8)"), 23)
        self.assertEqual(solve("-(2 + 3)"), -5)
        self.assertEqual(solve("1-(-(-7))"), -6)
        self.assertEqual(solve("2147483647"), 2147483647)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            # Only digits, signs, parentheses and spaces are generated, without leading zeros.
            expression = random_expression(random, 3)
            self.assertEqual(solve(expression), eval(expression))

    def test_large(self):
        nested = "(" * 149999 + "1" + ")" * 149999
        for expression, expected in ((nested, 1), ("1" + "-1" * 149999, -149998)):
            result, seconds = timed(solve, expression)
            self.assertEqual(result, expected)
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
