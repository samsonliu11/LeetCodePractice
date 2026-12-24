import unittest
from fractions import Fraction
from functools import cache
from itertools import combinations_with_replacement, permutations

from helpers import load_solution, timed

module = load_solution("0679-24-game.py")
solve = module.Solution().judgePoint24


@cache
def values(cards):
    """All values of expressions over the ordered cards, split at the root operator."""
    if len(cards) == 1:
        return frozenset([Fraction(cards[0])])
    results = set()
    for i in range(1, len(cards)):
        for a in values(cards[:i]):
            for b in values(cards[i:]):
                results |= {a + b, a - b, a * b}
                if b:
                    results.add(a / b)
    return frozenset(results)


class Test24GameTest(unittest.TestCase):
    def test_examples(self):
        self.assertTrue(solve([4, 1, 8, 7]))
        self.assertFalse(solve([1, 2, 1, 2]))
        # Solvable only through the fraction 8 / (3 - 8 / 3).
        self.assertTrue(solve([3, 3, 8, 8]))

    def test_all_hands(self):
        for hand in combinations_with_replacement(range(1, 10), 4):
            expected = any(24 in values(order) for order in set(permutations(hand)))
            self.assertEqual(solve(list(hand)), expected, hand)

    def test_time(self):
        self.assertLess(timed(solve, [1, 1, 1, 1])[1], 1)


if __name__ == "__main__":
    unittest.main()
