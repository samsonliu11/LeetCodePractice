import unittest
from itertools import combinations, groupby

from helpers import load_solution, rng, timed

module = load_solution("1531-string-compression-ii.py")
solve = module.Solution().getLengthOfOptimalCompression


def brute(s, k):
    def encoded(text):
        sizes = [len(list(group)) for _, group in groupby(text)]
        return sum(1 + (len(str(size)) if size > 1 else 0) for size in sizes)
    return min(encoded(kept) for removed in range(k + 1) for kept in combinations(s, len(s) - removed))


class StringCompressionIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve("aaabcccd", 2), 4)
        self.assertEqual(solve("aabbaa", 2), 2)
        self.assertEqual(solve("a" * 11, 0), 3)
        self.assertEqual(solve("a", 1), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            s = "".join(random.choices("abc"[:random.randint(1, 3)], k=random.randint(1, 12)))
            k = random.randint(0, min(5, len(s)))
            self.assertEqual(solve(s, k), brute(s, k), (s, k))

    def test_large(self):
        for s in ("a" * 100, "ab" * 50):
            result, seconds = timed(solve, s, 50)
            self.assertEqual(result, 3)
            self.assertLess(seconds, 2)
        self.assertEqual(solve("a" * 100, 0), 4)


if __name__ == "__main__":
    unittest.main()
