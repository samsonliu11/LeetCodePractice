import unittest
from itertools import groupby

from helpers import load_solution, rng

module = load_solution("3399-smallest-substring-with-identical-characters-ii.py")
solve = module.Solution().minLength


class SmallestSubstringWithIdenticalCharactersIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('000001', 1), 2)
        self.assertEqual(solve('0000', 2), 1)
        self.assertEqual(solve('0101', 0), 1)

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(1, 9)
            s = "".join(random.choices("01", weights=[1, 3], k=n))
            ops = random.randint(0, n)
            expected = n
            for mask in range(1 << n):
                if mask.bit_count() <= ops:
                    t = "".join(str(int(c) ^ (mask >> i & 1)) for i, c in enumerate(s))
                    expected = min(expected, max(len(list(g)) for _, g in groupby(t)))
            self.assertEqual(solve(s, ops), expected)


if __name__ == "__main__":
    unittest.main()
