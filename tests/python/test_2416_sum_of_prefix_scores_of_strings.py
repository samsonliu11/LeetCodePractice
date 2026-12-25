import unittest

from helpers import load_solution, rng, timed

module = load_solution("2416-sum-of-prefix-scores-of-strings.py")
solve = module.Solution().sumPrefixScores


class SumOfPrefixScoresOfStringsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(['abc', 'ab', 'bc', 'b']), [5, 4, 3, 2])
        self.assertEqual(solve(['abcd']), [4])

    def test_random(self):
        random = rng()
        for _ in range(500):
            words = ["".join(random.choices("ab", k=random.randint(1, 5))) for _ in range(random.randint(1, 8))]
            expected = [sum(other.startswith(word[:i]) for other in words for i in range(1, len(word) + 1)) for word in words]
            self.assertEqual(solve(words), expected)

    def test_large(self):
        result, seconds = timed(solve, ["a" * 1000] * 1000)
        self.assertEqual(result, [10**6] * 1000)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
