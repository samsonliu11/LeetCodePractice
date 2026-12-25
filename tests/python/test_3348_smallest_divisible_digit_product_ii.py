import unittest

from helpers import load_solution, rng, timed

module = load_solution("3348-smallest-divisible-digit-product-ii.py")
solve = module.Solution().smallestNumber


class SmallestDivisibleDigitProductIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('1234', 256), '1488')
        self.assertEqual(solve('12355', 50), '12355')
        self.assertEqual(solve('11111', 26), '-1')

    def test_random(self):
        random = rng()

        def product(x):
            result = 1
            while x:
                result *= x % 10
                x //= 10
            return result

        for _ in range(500):
            num = random.randint(10, 3000)
            t = random.choice((1, 2, 6, 7, 11, 12, 18, 24, 36, 40, 48, 54, 72, 96, 105, 128, 144, 162, 210, 256, 432, 1296, 1728))
            if t == 11:
                expected = -1
            else:
                expected = num
                while not (value := product(expected)) or value % t:
                    expected += 1
            self.assertEqual(solve(str(num), t), str(expected))

    def test_large(self):
        for num, t in (("9" * 200000, 2**46), ("1" * 200000, 7**16), ("1" + "0" * 199999, 6**17)):
            result, seconds = timed(solve, num, t)
            self.assertGreaterEqual(len(result), len(num))
            self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
