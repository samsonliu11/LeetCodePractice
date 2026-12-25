import unittest
from itertools import product

from helpers import load_solution, timed

module = load_solution("0936-stamping-the-sequence.py")
solve = module.Solution().movesToStamp


def replay(stamp, n, moves):
    s = "?" * n
    for start in moves:
        assert 0 <= start <= n - len(stamp)
        s = s[:start] + stamp + s[start + len(stamp):]
    return s


def reachable(stamp, n):
    seen = {"?" * n}
    stack = list(seen)
    while stack:
        now = stack.pop()
        for start in range(n - len(stamp) + 1):
            after = now[:start] + stamp + now[start + len(stamp):]
            if after not in seen:
                seen.add(after)
                stack.append(after)
    return {s for s in seen if "?" not in s}


class StampingTheSequenceTest(unittest.TestCase):
    def check(self, stamp, target, possible):
        moves = solve(stamp, target)
        self.assertEqual(bool(moves), possible, (stamp, target))
        if possible:
            self.assertLessEqual(len(moves), 10 * len(target))
            self.assertEqual(replay(stamp, len(target), moves), target)

    def test_examples(self):
        self.check("abc", "ababc", True)
        self.check("abca", "aabcaca", True)

    def test_exhaustive(self):
        for m in range(1, 5):
            for stamp in map("".join, product("ab", repeat=m)):
                for n in range(m, 8):
                    possible = reachable(stamp, n)
                    for target in map("".join, product("ab", repeat=n)):
                        self.check(stamp, target, target in possible)

    def test_large(self):
        for m in (1, 500, 1000):
            moves, seconds = timed(solve, "a" * m, "a" * 1000)
            self.assertEqual(replay("a" * m, 1000, moves), "a" * 1000)
            self.assertLess(seconds, 2)
        # Three overlapping stamps, the middle one last.
        self.check("ab" * 250, "ab" * 249 + "a" + "ab" * 250 + "b", True)
        # The final letter always comes from the end of a stamp.
        self.check("ab" * 250, "ab" * 499 + "ba", False)


if __name__ == "__main__":
    unittest.main()
