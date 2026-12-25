import unittest

from helpers import load_solution, rng, timed

module = load_solution("0336-palindrome-pairs.py")
solve = module.Solution().palindromePairs


def brute(words):
    return [[i, j] for i, a in enumerate(words) for j, b in enumerate(words)
            if i != j and a + b == (a + b)[::-1]]


class PalindromePairsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(
            solve(['abcd', 'dcba', 'lls', 's', 'sssll']),
            [[0, 1], [1, 0], [3, 2], [2, 4]],
        )
        self.assertEqual(solve(['bat', 'tab', 'cat']), [[0, 1], [1, 0]])
        self.assertEqual(solve(['a', '']), [[0, 1], [1, 0]])

    def test_examples(self):
        self.assertEqual(sorted(solve(["abcd", "dcba", "lls", "s", "sssll"])),
                         [[0, 1], [1, 0], [2, 4], [3, 2]])
        self.assertEqual(sorted(solve(["bat", "tab", "cat"])), [[0, 1], [1, 0]])
        self.assertEqual(sorted(solve(["a", ""])), [[0, 1], [1, 0]])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            words = list({"".join(random.choices("ab", k=random.randint(0, 5)))
                          for _ in range(random.randint(1, 12))})
            self.assertEqual(sorted(solve(words)), brute(words), words)

    def test_large(self):
        random = rng()
        words = ["a" * i for i in range(301)]
        self.assertEqual(len(solve(words)), 301 * 300)
        words = list({"".join(random.choices("ab", k=300)) for _ in range(1000)})
        _, seconds = timed(solve, words)
        self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
