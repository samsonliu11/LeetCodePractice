import unittest
from itertools import combinations
from os.path import commonprefix

from helpers import load_solution, rng, timed

module = load_solution("3485-longest-common-prefix-of-k-strings-after-removal.py")
solve = module.Solution().longestCommonPrefix


class LongestCommonPrefixOfKStringsAfterRemovalTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(['jump', 'run', 'run', 'jump', 'run'], 2), [3, 4, 4, 3, 4])
        self.assertEqual(solve(['dog', 'racer', 'car'], 2), [0, 0, 0])

    def test_random(self):
        random = rng()
        for _ in range(600):
            words = ["".join(random.choices("ab", k=random.randint(1, 5))) for _ in range(random.randint(1, 7))]
            k = random.randint(1, len(words))
            expected = []
            for i in range(len(words)):
                rest = words[:i] + words[i + 1:]
                expected.append(max((len(commonprefix(group)) for group in combinations(rest, k)), default=0))
            self.assertEqual(solve(words, k), expected)

    def test_large(self):
        for words in (["a" * 10000] * 10, ["a"] * 100000, ["a" * i for i in range(1, 447)]):
            _, seconds = timed(solve, words, 2)
            self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
