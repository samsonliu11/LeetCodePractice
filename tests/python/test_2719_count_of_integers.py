import unittest

from helpers import load_solution, rng

module = load_solution("2719-count-of-integers.py")
solve = module.Solution().count


class CountOfIntegersTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('1', '12', 1, 8), 11)
        self.assertEqual(solve('1', '5', 1, 5), 5)

    def test_random(self):
        random = rng()
        for _ in range(300):
            a, b = sorted(random.randint(1, 3000) for _ in range(2))
            low, high = sorted(random.randint(1, 30) for _ in range(2))
            expected = sum(low <= sum(map(int, str(x))) <= high for x in range(a, b + 1))
            self.assertEqual(solve(str(a), str(b), low, high), expected)

    def test_limit(self):
        self.assertEqual(solve("1", str(10**22), 1, 400), 10**22 % (10**9 + 7))


if __name__ == "__main__":
    unittest.main()
