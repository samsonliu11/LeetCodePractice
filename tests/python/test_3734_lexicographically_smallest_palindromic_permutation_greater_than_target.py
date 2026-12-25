import unittest
from itertools import permutations

from helpers import load_solution, rng

module = load_solution("3734-lexicographically-smallest-palindromic-permutation-greater-than-target.py")
solve = module.Solution().lexPalindromicPermutation


class LexicographicallySmallestPalindromicPermutationGreaterThanTargetTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('baba', 'abba'), 'baab')
        self.assertEqual(solve('baba', 'bbaa'), '')
        self.assertEqual(solve('abc', 'abb'), '')
        self.assertEqual(solve('aac', 'abb'), 'aca')

    def test_random(self):
        random = rng()
        for _ in range(600):
            n = random.randint(1, 7)
            half = random.choices("abc", k=n // 2)
            letters = half * 2 + random.choices("abc", k=n % 2)
            if random.random() < 0.1:
                letters = random.choices("abc", k=n)
            s, target = "".join(letters), "".join(random.choices("abc", k=n))
            options = {"".join(p) for p in permutations(s) if p == p[::-1]}
            self.assertEqual(solve(s, target), min((t for t in options if t > target), default=""))


if __name__ == "__main__":
    unittest.main()
