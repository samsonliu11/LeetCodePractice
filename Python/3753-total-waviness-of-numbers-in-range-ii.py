# Time: O(log n) after listing the 1000 digit triples
# Space: O(1)
# Topic: Math, Counting, Digit DP
from bisect import bisect_left


class Solution:
    def totalWaviness(self, num1: int, num2: int) -> int:
        wavy = [t for t in range(1000) if (t // 10 % 10 - t // 100) * (t // 10 % 10 - t % 10) > 0]
        # Below a number's first digit there is nothing to compare, so 0xy cannot lead.
        leading = [t for t in wavy if t >= 100]

        def below(x):
            total, unit = 0, 1
            while x >= 100 * unit:
                above, here = divmod(x // unit, 1000)
                triples = wavy if above else leading
                if above:
                    total += (above * len(wavy) - len(wavy) + len(leading)) * unit
                # The digits above equal those of x: smaller triples are free below, an equal one is not.
                i = bisect_left(triples, here)
                total += i * unit
                if i < len(triples) and triples[i] == here:
                    total += x % unit
                unit *= 10
            return total

        return below(num2 + 1) - below(num1)
