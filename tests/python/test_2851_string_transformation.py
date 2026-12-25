import unittest

from helpers import load_solution, rng, timed

module = load_solution("2851-string-transformation.py")
solve = module.Solution().numberOfWays


class StringTransformationTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abcd', 'cdab', 2), 2)
        self.assertEqual(solve('ababab', 'ababab', 1), 2)

    def test_random(self):
        random = rng()
        for _ in range(800):
            n = random.randint(2, 6)
            s = "".join(random.choices("ab", k=n))
            shift = random.randrange(n)
            t = s[shift:] + s[:shift] if random.random() < 0.8 else "".join(random.choices("ab", k=n))
            k = random.randint(1, 5)
            ways = [1] + [0] * (n - 1)
            for _ in range(k):
                ways = [sum(ways) - x for x in ways]
            expected = sum(ways[i] for i in range(n) if s[i:] + s[:i] == t)
            self.assertEqual(solve(s, t, k), expected % (10**9 + 7))

    def test_large(self):
        _, seconds = timed(solve, "a" * 500000, "a" * 500000, 10**15)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
