import unittest

from helpers import load_solution, rng, timed

module = load_solution("3292-minimum-number-of-valid-strings-to-form-target-ii.py")
solve = module.Solution().minValidStrings


class MinimumNumberOfValidStringsToFormTargetIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(['abc', 'aaaaa', 'bcdef'], 'aabcdabc'), 3)
        self.assertEqual(solve(['abababab', 'ab'], 'ababaababa'), 2)
        self.assertEqual(solve(['abcdef'], 'xyz'), -1)

    def test_random(self):
        random = rng()
        possible = 0
        for _ in range(1500):
            target = "".join(random.choices("abc", k=random.randint(1, 10)))
            words = ["".join(random.choices("abc", k=random.randint(1, 6))) for _ in range(random.randint(1, 5))]
            prefixes = {word[:i] for word in words for i in range(1, len(word) + 1)}
            best = [0] + [10**9] * len(target)
            for i in range(len(target)):
                for part in prefixes:
                    if target.startswith(part, i):
                        best[i + len(part)] = min(best[i + len(part)], best[i] + 1)
            expected = best[-1] if best[-1] < 10**9 else -1
            possible += expected > 0
            self.assertEqual(solve(words, target), expected)
        self.assertGreater(possible, 200)

    def test_large(self):
        result, seconds = timed(solve, ["a" * 49999 + "b", "a" * 50000], "a" * 50000)
        self.assertEqual(result, 1)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
