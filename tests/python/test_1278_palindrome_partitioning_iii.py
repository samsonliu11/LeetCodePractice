import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("1278-palindrome-partitioning-iii.py")
solve = module.Solution().palindromePartition


def brute(s, k):
    best = len(s)
    for cuts in combinations(range(1, len(s)), k - 1):
        parts = [s[a:b] for a, b in zip((0, *cuts), (*cuts, len(s)))]
        best = min(best, sum(sum(a != b for a, b in zip(p, p[::-1])) // 2 for p in parts))
    return best


class PalindromePartitioningIiiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abc', 2), 1)
        self.assertEqual(solve('aabbc', 3), 0)
        self.assertEqual(solve('leetcode', 8), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            s = "".join(random.choices("abc", k=random.randint(1, 9)))
            k = random.randint(1, len(s))
            self.assertEqual(solve(s, k), brute(s, k))

    def test_large(self):
        s = "abcdefghij" * 10
        self.assertEqual(solve(s, 100), 0)
        result, seconds = timed(solve, s, 50)
        self.assertGreaterEqual(result, 0)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
