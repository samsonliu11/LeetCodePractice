import unittest
from itertools import combinations

from helpers import load_solution, rng

module = load_solution("1520-maximum-number-of-non-overlapping-substrings.py")


def solve(*args):
    return sorted(module.Solution().maxNumOfSubstrings(*args))


class MaximumNumberOfNonOverlappingSubstringsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('adefaddaccc'), ['ccc', 'e', 'f'])
        self.assertEqual(solve('abbaccd'), ['bb', 'cc', 'd'])

    def test_random(self):
        random = rng()
        for _ in range(500):
            s = "".join(random.choices("abcde", k=random.randint(1, 9)))
            closed = []
            for i in range(len(s)):
                for j in range(i, len(s)):
                    if not set(s[i:j + 1]) & set(s[:i] + s[j + 1:]):
                        closed.append((i, j))
            best = None
            for size in range(1, 6):
                for group in combinations(closed, size):
                    if all(a[1] < b[0] for a, b in zip(group, group[1:])):
                        key = -size, sum(j - i + 1 for i, j in group)
                        if best is None or key < best[0]:
                            best = key, sorted(s[i:j + 1] for i, j in group)
            self.assertEqual(sorted(solve(s)), best[1])


if __name__ == "__main__":
    unittest.main()
