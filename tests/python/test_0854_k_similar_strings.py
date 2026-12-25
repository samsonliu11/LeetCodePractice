import unittest

from helpers import load_solution, rng, timed

module = load_solution("0854-k-similar-strings.py")
solve = module.Solution().kSimilarity


def brute(s1, s2):
    layer, swaps = {s1}, 0
    seen = set(layer)
    while s2 not in layer:
        layer = {s[:i] + s[j] + s[i + 1:j] + s[i] + s[j + 1:]
                 for s in layer for i in range(len(s)) for j in range(i + 1, len(s))} - seen
        seen |= layer
        swaps += 1
    return swaps


class KSimilarStringsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('ab', 'ba'), 1)
        self.assertEqual(solve('abc', 'bca'), 2)

    def test_random(self):
        random = rng()
        for _ in range(150):
            s1 = "".join(random.choices("abcdef"[:random.randint(2, 6)], k=random.randint(1, 7)))
            s2 = "".join(random.sample(s1, len(s1)))
            self.assertEqual(solve(s1, s2), brute(s1, s2), (s1, s2))

    def test_large(self):
        random = rng()
        for _ in range(60):
            s1 = "".join(random.choices("abcdef", k=20))
            s2 = "".join(random.sample(s1, 20))
            _, seconds = timed(solve, s1, s2)
            self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
