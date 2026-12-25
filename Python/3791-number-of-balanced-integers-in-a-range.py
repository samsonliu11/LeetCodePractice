# Time: O(d^2) for d digits, with constant factors for the digit base
# Space: O(d^2)
# Topic: Digit DP, Dynamic Programming, Math
from functools import cache


class Solution:
    def countBalanced(self, low: int, high: int) -> int:

        @cache
        def free(places, difference):
            # Digit strings whose alternating sum, last digit positive, cancels the difference.
            if not places:
                return int(difference == 0)
            sign = 1 if places % 2 else -1
            return sum(free(places - 1, difference + sign * d) for d in range(10))

        def below(x):
            # Balanced numbers from 0 to x - 1; leading zeros change nothing.
            digits = str(x)
            total = difference = 0
            for i, c in enumerate(digits):
                left = len(digits) - i
                sign = 1 if left % 2 else -1
                total += sum(free(left - 1, difference + sign * d) for d in range(int(c)))
                difference += sign * int(c)
            return total

        return below(high + 1) - below(low)
