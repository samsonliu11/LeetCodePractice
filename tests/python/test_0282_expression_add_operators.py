import re
import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("0282-expression-add-operators.py")
solve = module.Solution().addOperators


def brute(num, target):
    results = []
    for signs in product(("", "+", "-", "*"), repeat=len(num) - 1):
        text = num[0] + "".join(sign + digit for sign, digit in zip(signs, num[1:]))
        if not re.search(r"(?<!\d)0\d", text) and eval(text) == target:
            results.append(text)
    return results


class ExpressionAddOperatorsTest(unittest.TestCase):
    def test_examples(self):
        self.assertCountEqual(solve("123", 6), ["1*2*3", "1+2+3"])
        self.assertCountEqual(solve("232", 8), ["2*3+2", "2+3*2"])
        self.assertEqual(solve("3456237490", 9191), [])
        self.assertCountEqual(solve("105", 5), ["1*0+5", "10-5"])
        self.assertCountEqual(solve("00", 0), ["0+0", "0-0", "0*0"])

    def test_random(self):
        random = rng()
        for _ in range(300):
            num = "".join(random.choices(random.choice(("012", "0123456789")), k=random.randint(1, 5)))
            for target in (random.randint(-20, 40), eval(re.sub(r"(\d)", r"\1+", num)[:-1])):
                self.assertCountEqual(solve(num, target), brute(num, target), (num, target))

    def test_large(self):
        result, seconds = timed(solve, "2222222222", 20)
        self.assertIn("2+2+2+2+2+2+2+2+2+2", result)
        self.assertEqual(len(set(result)), len(result))
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
