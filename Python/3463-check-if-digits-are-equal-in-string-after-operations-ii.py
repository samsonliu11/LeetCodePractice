# Time: O(n)
# Space: O(n)
# Topic: Combinatorics, Math, Lucas' Theorem
from math import comb


class Solution:
    def hasSameDigits(self, s: str) -> bool:
        digits = list(map(int, s))
        # The final difference weighs neighboring differences by a row of Pascal's triangle.
        gaps = [a - b for a, b in zip(digits, digits[1:])]
        for p in (2, 5):
            row, places, rest = [1], [], len(gaps) - 1
            while rest:
                rest, digit = divmod(rest, p)
                places.append(digit)
            # Lucas: the row modulo p factors over the base-p digits.
            for digit in reversed(places):
                row = [value * comb(digit, i) % p for value in row for i in range(p)]
            if sum(a * b for a, b in zip(row, gaps)) % p:
                return False
        return True
