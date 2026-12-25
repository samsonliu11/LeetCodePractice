import sys
import unittest

from helpers import load_solution, rng, timed

module = load_solution("2117-abbreviating-the-product-of-a-range.py")
solve = module.Solution().abbreviateProduct


sys.set_int_max_str_digits(0)


class AbbreviatingTheProductOfARangeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(1, 4), '24e0')
        self.assertEqual(solve(2, 11), '399168e2')
        self.assertEqual(solve(371, 375), '7219856259e3')

    def test_against_text(self):
        random = rng()
        for _ in range(600):
            left = random.randint(1, 10000)
            right = min(10000, left + random.choice((0, 1, 2, 3, 5, 40, 400)))
            product = 1
            for x in range(left, right + 1):
                product *= x
            text = str(product)
            kept = text.rstrip("0")
            short = kept if len(kept) <= 10 else kept[:5] + "..." + kept[-5:]
            self.assertEqual(solve(left, right), f"{short}e{len(text) - len(kept)}")

    def test_large(self):
        result, seconds = timed(solve, 1, 10000)
        self.assertTrue(result.startswith("28462...") and result.endswith("e2499"))
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
