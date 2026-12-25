import unittest

from helpers import load_solution, rng, timed

module = load_solution("3999-minimum-number-of-string-groups-through-transformations.py")
solve = module.Solution().minimumGroups


class MinimumNumberOfStringGroupsThroughTransformationsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(['ntgwz', 'zwntg']), 1)
        self.assertEqual(solve(['abc', 'cab', 'bac', 'acb', 'bca', 'cba']), 3)
        self.assertEqual(solve(['leet', 'abb', 'bab', 'deed', 'edde', 'code', 'bba']), 5)

    def test_random(self):
        random = rng()

        def orbit(word):
            a, b = word[::2], word[1::2]
            found = set()
            for i in range(len(a)):
                for j in range(max(len(b), 1)):
                    x, y = a[i:] + a[:i], b[j:] + b[:j]
                    found.add("".join(p + q for p, q in zip(x, y + " ")).strip())
            return frozenset(found)

        for _ in range(800):
            size = random.randint(1, 8)
            words = ["".join(random.choices("ab", k=size)) for _ in range(random.randint(1, 8))]
            self.assertEqual(solve(words), len({orbit(word) for word in words}))

    def test_large(self):
        for words in (["a" * 499999 + "b"], ["ab"] * 100000, ["aabaab" * 80000]):
            result, seconds = timed(solve, words)
            self.assertEqual(result, 1)
            self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
