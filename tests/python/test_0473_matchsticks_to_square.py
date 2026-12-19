import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0473-matchsticks-to-square.py").Solution


def brute(sticks):
    total = sum(sticks)
    if total % 4:
        return False
    side = total // 4
    sides = [0] * 4

    def go(i):
        if i == len(sticks):
            return all(s == side for s in sides)
        for k in range(4):
            if sides[k] + sticks[i] <= side:
                sides[k] += sticks[i]
                if go(i + 1):
                    return True
                sides[k] -= sticks[i]
        return False

    return go(0)


class TestMakesquare(unittest.TestCase):
    def test_examples(self):
        self.assertTrue(Solution().makesquare([1, 1, 2, 2, 2]))
        self.assertFalse(Solution().makesquare([3, 3, 3, 3, 4]))

    def test_edge_cases(self):
        self.assertFalse(Solution().makesquare([4]))
        self.assertTrue(Solution().makesquare([1, 1, 1, 1]))
        self.assertFalse(Solution().makesquare([1, 1, 1, 1, 4]))
        self.assertTrue(Solution().makesquare([10**8] * 4))
        self.assertTrue(Solution().makesquare([5, 5, 5, 5, 4, 4, 4, 4, 3, 3, 3, 3]))

    def test_random_against_brute(self):
        r = rng(473)
        for _ in range(1500):
            sticks = [r.randint(1, 6) for _ in range(r.randint(1, 9))]
            self.assertEqual(Solution().makesquare(sticks), brute(sticks))

    def test_max_constraints(self):
        r = rng(1)
        side = 10**8 * 3
        yes = []
        for parts in (4, 4, 4, 3):
            cuts = sorted(r.sample(range(1, side), parts - 1))
            yes += [b - a for a, b in zip([0] + cuts, cuts + [side])]
        r.shuffle(yes)
        no = [7] * 14 + [2]

        def workload():
            return [Solution().makesquare(s) for s in (yes, no) for _ in range(3)]

        out, seconds = timed(workload)
        self.assertEqual(out, [True] * 3 + [False] * 3)
        self.assertLess(seconds, 15.0)


if __name__ == "__main__":
    unittest.main()
