import re
import unittest

from helpers import load_solution, rng, timed

module = load_solution("3501-maximize-active-section-with-trade-ii.py")
solve = module.Solution().maxActiveSectionsAfterTrade


class MaximizeActiveSectionWithTradeIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('01', [[0, 1]]), [1])
        self.assertEqual(solve('0100', [[0, 3], [0, 2], [1, 3], [2, 3]]), [4, 3, 1, 1])
        self.assertEqual(solve('1000100', [[1, 5], [0, 6], [0, 4]]), [6, 7, 2])
        self.assertEqual(solve('01010', [[0, 3], [1, 4], [1, 3]]), [4, 4, 2])

    def test_random(self):
        random = rng()
        for _ in range(300):
            s = "".join(random.choices("01", k=random.randint(1, 20)))
            queries = [sorted((random.randrange(len(s)), random.randrange(len(s)))) for _ in range(6)]
            expected = []
            for l, r in queries:
                t = "1" + s[l:r + 1] + "1"
                best = t.count("1")
                for block in re.finditer("(?<=0)1+(?=0)", t):
                    cleared = t[:block.start()] + "0" * len(block.group()) + t[block.end():]
                    for zeros in re.finditer("(?<=1)0+(?=1)", cleared):
                        best = max(best, cleared.count("1") + len(zeros.group()))
                expected.append(s.count("1") + best - t.count("1"))
            self.assertEqual(solve(s, queries), expected)

    def test_large(self):
        _, seconds = timed(solve, "01" * 50000, [[i // 2, 99999 - i // 3] for i in range(100000)])
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
