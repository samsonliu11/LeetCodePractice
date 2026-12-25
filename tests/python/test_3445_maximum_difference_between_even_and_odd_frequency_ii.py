import unittest

from helpers import load_solution, rng, timed

module = load_solution("3445-maximum-difference-between-even-and-odd-frequency-ii.py")
solve = module.Solution().maxDifference


class MaximumDifferenceBetweenEvenAndOddFrequencyIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('12233', 4), -1)
        self.assertEqual(solve('1122211', 3), 1)
        self.assertEqual(solve('110', 3), -1)

    def test_random(self):
        random = rng()
        for _ in range(500):
            s = "".join(random.choices("01234"[:random.randint(2, 5)], k=random.randint(3, 14)))
            k = random.randint(1, len(s))
            expected = None
            for i in range(len(s)):
                for j in range(i + k, len(s) + 1):
                    counts = [s[i:j].count(c) for c in set(s[i:j])]
                    odd, even = [c for c in counts if c % 2], [c for c in counts if c % 2 == 0]
                    if odd and even:
                        value = max(odd) - min(even)
                        expected = value if expected is None else max(expected, value)
            if expected is not None:
                self.assertEqual(solve(s, k), expected)

    def test_large(self):
        _, seconds = timed(solve, "01234" * 6000, 100)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
