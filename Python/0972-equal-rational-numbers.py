# Time: O(1) for the given lengths
# Space: O(1)
# Topic: Math, String, Number Theory
from fractions import Fraction


class Solution:
    def isRationalEqual(self, s: str, t: str) -> bool:

        def value(text):
            fixed, _, repeat = text.rstrip(")").partition("(")
            whole, _, tail = fixed.partition(".")
            total = Fraction(int(whole + tail), 10 ** len(tail))
            if repeat:
                # 0.(d) equals d / 99...9, shifted behind the fixed digits.
                total += Fraction(int(repeat), (10 ** len(repeat) - 1) * 10 ** len(tail))
            return total

        return value(s) == value(t)
