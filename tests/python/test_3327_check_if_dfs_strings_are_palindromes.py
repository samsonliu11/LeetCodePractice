import unittest

from helpers import load_solution, rng, timed

module = load_solution("3327-check-if-dfs-strings-are-palindromes.py")
solve = module.Solution().findAnswer


class CheckIfDfsStringsArePalindromesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([-1, 0, 0, 1, 1, 2], 'aababa'), [True, True, False, True, True, True])
        self.assertEqual(solve([-1, 0, 0, 0, 0], 'aabcb'), [True, True, True, True, True])

    def test_random(self):
        random = rng()
        for _ in range(1200):
            n = random.randint(1, 12)
            names = [0] + random.sample(range(1, n), n - 1)
            parent = [-1] * n
            for v in range(1, n):
                parent[names[v]] = names[random.randrange(v)]
            s = "".join(random.choices("ab", (4, 1), k=n))

            def text(x):
                return "".join(text(y) for y in range(n) if parent[y] == x) + s[x]

            expected = [text(x) == text(x)[::-1] for x in range(n)]
            self.assertEqual(solve(parent, s), expected, (parent, s))

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, list(range(-1, n - 1)), "a" * n)
        self.assertTrue(all(result))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
