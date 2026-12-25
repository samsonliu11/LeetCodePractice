import unittest

from helpers import load_solution, rng, timed

module = load_solution("1092-shortest-common-supersequence.py")
solve = module.Solution().shortestCommonSupersequence


def contains(text, part):
    letters = iter(text)
    return all(c in letters for c in part)


def shortest(a, b):
    """Breadth-first search over (i, j): letters of a and b already covered."""
    layer, steps = {(0, 0)}, 0
    while (len(a), len(b)) not in layer:
        layer = {(i + (a[i:i + 1] == c), j + (b[j:j + 1] == c))
                 for i, j in layer for c in (a[i:i + 1], b[j:j + 1]) if c}
        steps += 1
    return steps


class ShortestCommonSupersequenceTest(unittest.TestCase):
    def check(self, a, b, length):
        result = solve(a, b)
        self.assertEqual(len(result), length, (a, b))
        self.assertTrue(contains(result, a) and contains(result, b))

    def test_examples(self):
        self.check("abac", "cab", 5)
        self.check("aaaaaaaa", "aaaaaaaa", 8)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            a, b = ("".join(random.choices("abc", k=random.randint(1, 9))) for _ in "ab")
            self.check(a, b, shortest(a, b))

    def test_large(self):
        random = rng()
        a, b = ("".join(random.choices("abcd", k=1000)) for _ in "ab")
        result, seconds = timed(solve, a, b)
        self.assertTrue(contains(result, a) and contains(result, b))
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
