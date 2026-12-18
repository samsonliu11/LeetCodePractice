import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0464-can-i-win.py").Solution


def brute(m, total):
    if total <= 0:
        return True
    if m * (m + 1) // 2 < total:
        return False

    def go(avail, need):
        return any(x >= need or not go(avail - {x}, need - x) for x in avail)

    return go(frozenset(range(1, m + 1)), total)


class TestCanIWin(unittest.TestCase):
    def test_examples(self):
        self.assertFalse(Solution().canIWin(10, 11))
        self.assertTrue(Solution().canIWin(10, 0))
        self.assertTrue(Solution().canIWin(10, 1))

    def test_edge_cases(self):
        self.assertTrue(Solution().canIWin(1, 1))
        self.assertFalse(Solution().canIWin(1, 2))
        self.assertFalse(Solution().canIWin(5, 50))
        self.assertTrue(Solution().canIWin(4, 6))
        self.assertFalse(Solution().canIWin(20, 210))

    def test_random_against_brute(self):
        r = rng(464)
        for _ in range(300):
            m = r.randint(1, 7)
            total = r.randint(0, 30)
            self.assertEqual(Solution().canIWin(m, total), brute(m, total), (m, total))

    def test_max_constraints(self):
        out, seconds = timed(lambda: [Solution().canIWin(20, t) for t in (152, 189, 200, 209)])
        self.assertEqual(len(out), 4)
        self.assertLess(seconds, 20.0)


if __name__ == "__main__":
    unittest.main()
