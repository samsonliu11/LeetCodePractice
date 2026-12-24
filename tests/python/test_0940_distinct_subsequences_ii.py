import unittest
from itertools import combinations

from helpers import load_solution, rng, timed

module = load_solution("0940-distinct-subsequences-ii.py")
solve = module.Solution().distinctSubseqII


def brute(s):
    return len({chosen for size in range(1, len(s) + 1) for chosen in combinations(s, size)})


class DistinctSubsequencesIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual([solve("abc"), solve("aba"), solve("aaa"), solve("z")], [7, 6, 3, 1])

    def test_random(self):
        random = rng()
        for _ in range(1000):
            s = "".join(random.choices("abcd"[:random.randint(1, 4)], k=random.randint(1, 10)))
            self.assertEqual(solve(s), brute(s), s)

    def test_large(self):
        result, seconds = timed(solve, "a" * 2000)
        self.assertEqual(result, 2000)
        self.assertLess(seconds, 0.1)
        # Exact big-integer recurrence over next occurrences, scanned from the right.
        s = ("abcdefghijklmnopqrstuvwxyz" * 77)[:2000]
        following, count = {}, 1
        for letter in reversed(s):
            count, following[letter] = 2 * count - following.get(letter, 0), count
        self.assertEqual(solve(s), (count - 1) % (10**9 + 7))


if __name__ == "__main__":
    unittest.main()
