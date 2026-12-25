# Time: O(d^2) for d digits, after listing the 1500 monotone numbers
# Space: O(d^2)
# Topic: Digit DP, Combinatorics, Enumeration
from bisect import bisect_left
from itertools import combinations


class Solution:
    def countFancy(self, l: int, r: int) -> int:

        def good(x):
            s = str(x)
            steps = list(zip(s, s[1:]))
            return all(a < b for a, b in steps) or all(a > b for a, b in steps)

        # Monotone numbers are digit subsets, read upwards or downwards.
        monotone = set()
        for size in range(1, 11):
            for digits in combinations("0123456789", size):
                monotone.update((int("".join(digits)), int("".join(reversed(digits)))))
        # Those the digit sum test misses.
        extra = sorted(x for x in monotone if not good(sum(map(int, str(x)))))
        # sums[p][s]: strings of p digits with digit sum s.
        sums = [[1]]
        for _ in range(len(str(r))):
            last = sums[-1]
            sums.append([sum(last[max(0, s - 9):s + 1]) for s in range(len(last) + 9)])

        def below(x):
            digits = list(map(int, str(x)))
            found, prefix = bisect_left(extra, x), 0
            for places, digit in zip(range(len(digits) - 1, -1, -1), digits):
                for d in range(digit):
                    found += sum(count for s, count in enumerate(sums[places]) if good(prefix + d + s))
                prefix += digit
            return found

        return below(r + 1) - below(l)
