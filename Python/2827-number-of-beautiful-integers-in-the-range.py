# Time: O(d^2 * k) for d digits, times 10
# Space: O(d^2 * k)
# Topic: Digit DP, Dynamic Programming, Memoization
from functools import cache


class Solution:
    def numberOfBeautifulIntegers(self, low: int, high: int, k: int) -> int:

        @cache
        def free(places, balance, rest):
            # Completions of a started number; balance is odd digits minus even digits.
            if not places:
                return int(balance == 0 == rest)
            return sum(free(places - 1, balance + (1 if d % 2 else -1), (10 * rest + d) % k) for d in range(10))

        def below(x):
            digits = list(map(int, str(x)))
            # Shorter numbers, then those that first differ from x at place i.
            total = sum(free(places, 1 if d % 2 else -1, d % k) for places in range(len(digits) - 1) for d in range(1, 10))
            balance = rest = 0
            for i, digit in enumerate(digits):
                for d in range(i == 0, digit):
                    total += free(len(digits) - 1 - i, balance + (1 if d % 2 else -1), (10 * rest + d) % k)
                balance += 1 if digit % 2 else -1
                rest = (10 * rest + digit) % k
            return total

        return below(high + 1) - below(low)
