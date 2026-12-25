import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("2514-count-anagrams.py")
solve = module.Solution().countAnagrams


def brute(s):
    total = 1
    for word in s.split():
        total *= len(set(permutations(word)))
    return total


class CountAnagramsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('too hot'), 18)
        self.assertEqual(solve('aa'), 1)

    def test_random(self):
        random = rng()
        for _ in range(300):
            s = " ".join("".join(random.choices("abc", k=random.randint(1, 6)))
                         for _ in range(random.randint(1, 4)))
            self.assertEqual(solve(s), brute(s) % (10**9 + 7), s)

    def test_large(self):
        self.assertEqual(solve("a" * 10**5), 1)
        result, seconds = timed(solve, "ab " * 33333 + "a")
        self.assertEqual(result, pow(2, 33333, 10**9 + 7))
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
