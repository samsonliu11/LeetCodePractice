# Time: O(n + log^2 t) for n digits
# Space: O(n)
# Topic: Greedy, String, Number Theory
from functools import cache
from math import gcd


class Solution:
    def smallestNumber(self, num: str, t: int) -> str:
        rest = t
        for p in (2, 3, 5, 7):
            while rest % p == 0:
                rest //= p
        if rest > 1:
            return "-1"

        @cache
        def need(x):
            # Fewest digits whose product is a multiple of x.
            power = []
            for p in (2, 3, 5, 7):
                power.append(0)
                while x % p == 0:
                    x //= p
                    power[-1] += 1
            twos, threes, fives, sevens = power
            plain = (twos + 2) // 3 + (threes + 1) // 2
            with_six = 1 + (max(twos - 1, 0) + 2) // 3 + max(threes, 1) // 2
            return fives + sevens + min(plain, with_six)

        def fill(x, places):
            digits = ["1" * (places - need(x))]
            for left in range(need(x) - 1, -1, -1):
                digit = next(d for d in range(1, 10) if need(x // gcd(x, d)) <= left)
                digits.append(str(digit))
                x //= gcd(x, digit)
            return "".join(digits)

        n = len(num)
        # open_factor[i]: part of t still missing after the first i digits, up to the first zero.
        open_factor = [t]
        for c in num:
            if c == "0":
                break
            open_factor.append(open_factor[-1] // gcd(open_factor[-1], int(c)))
        if len(open_factor) > n and open_factor[n] == 1:
            return num
        for i in range(min(n, len(open_factor)) - 1, -1, -1):
            for digit in range(int(num[i]) + 1, 10):
                x = open_factor[i] // gcd(open_factor[i], digit)
                if need(x) <= n - 1 - i:
                    return num[:i] + str(digit) + fill(x, n - 1 - i)
        return fill(t, max(n + 1, need(t)))
