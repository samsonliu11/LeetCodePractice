import unittest

from helpers import load_solution, rng

module = load_solution("2999-count-the-number-of-powerful-integers.py")
solve = module.Solution().numberOfPowerfulInt


class CountTheNumberOfPowerfulIntegersTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(1, 6000, 4, '124'), 5)
        self.assertEqual(solve(15, 215, 6, '10'), 2)
        self.assertEqual(solve(1000, 2000, 4, '3000'), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            start, finish = sorted(random.randint(1, 5000) for _ in range(2))
            limit = random.randint(1, 9)
            size = random.randint(1, len(str(finish)))
            s = str(random.randint(1, limit)) + "".join(str(random.randint(0, limit)) for _ in range(size - 1))
            expected = sum(str(x).endswith(s) and max(str(x)) <= str(limit) for x in range(start, finish + 1))
            self.assertEqual(solve(start, finish, limit, s), expected)

    def test_limit(self):
        self.assertEqual(solve(1, 10**15, 9, "1"), 10**14)


if __name__ == "__main__":
    unittest.main()
