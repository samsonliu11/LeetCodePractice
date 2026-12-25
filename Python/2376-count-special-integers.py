# Time: O(log^2 n)
# Space: O(log n)
# Topic: Digit DP, Combinatorics, Math
from math import perm


class Solution:
    def countSpecialNumbers(self, n: int) -> int:
        digits = list(map(int, str(n + 1)))
        size = len(digits)
        total = sum(9 * perm(9, length - 1) for length in range(1, size))
        used = set()
        for i, digit in enumerate(digits):
            # Numbers below n + 1 that first differ from it at place i.
            smaller = sum(d not in used for d in range(i == 0, digit))
            total += smaller * perm(9 - i, size - 1 - i) if i < 10 else 0
            if digit in used:
                break
            used.add(digit)
        return total
