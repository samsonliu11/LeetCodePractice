import unittest

from helpers import load_solution, rng

module = load_solution("0972-equal-rational-numbers.py")
solve = module.Solution().isRationalEqual


class EqualRationalNumbersTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('0.(52)', '0.5(25)'), True)
        self.assertEqual(solve('0.1666(6)', '0.166(66)'), True)
        self.assertEqual(solve('0.9(9)', '1.'), True)

    def test_random(self):
        random = rng()

        def digits(text):
            # First 40 places as an integer; equal numbers differ by at most one unit there.
            if "(" in text:
                fixed, repeat = text[:-1].split("(")
                text = fixed + repeat * 60
            whole, _, tail = text.partition(".")
            return int(whole + (tail + "0" * 60)[:40])

        equal = 0
        for _ in range(8000):
            pair = []
            for _ in range(2):
                text = str(random.randint(0, 1)) + "." + "".join(random.choices("09", k=random.randint(0, 3)))
                if random.random() < 0.8:
                    text += "(" + "".join(random.choices("09", k=random.randint(1, 4))) + ")"
                pair.append(text)
            expected = abs(digits(pair[0]) - digits(pair[1])) <= 1
            equal += expected
            self.assertEqual(solve(*pair), expected)
        self.assertGreater(equal, 200)


if __name__ == "__main__":
    unittest.main()
