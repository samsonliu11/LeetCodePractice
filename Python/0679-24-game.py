# Time: O(1), at most 4! * 3! * 6^3 ordered reductions
# Space: O(1)
# Topic: Backtracking, Math
from fractions import Fraction
from itertools import combinations


class Solution:
    def judgePoint24(self, cards: list[int]) -> bool:
        # Exact rationals avoid any tolerance when divisions do not cancel until the end.
        return self._reaches([Fraction(card) for card in cards])

    def _reaches(self, values: list[Fraction]) -> bool:
        if len(values) == 1:
            return values[0] == 24
        # Every expression tree starts by combining some pair of the current values.
        for i, j in combinations(range(len(values)), 2):
            a, b = values[i], values[j]
            rest = [value for index, value in enumerate(values) if index not in (i, j)]
            results = {a + b, a - b, b - a, a * b}
            if a:
                results.add(b / a)
            if b:
                results.add(a / b)
            if any(self._reaches([*rest, result]) for result in results):
                return True
        return False
