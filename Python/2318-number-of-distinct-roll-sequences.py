# Time: O(s^3 * log n) for s = 22 legal pairs of rolls
# Space: O(s^2)
# Topic: Math, Matrix, Dynamic Programming
from math import gcd


class Solution:
    def distinctSequences(self, n: int) -> int:
        if n == 1:
            return 6
        mod = 10**9 + 7
        faces = range(1, 7)
        # The last two rolls are the state; the next roll must be coprime and differ from both.
        pairs = [(a, b) for a in faces for b in faces if a != b and gcd(a, b) == 1]
        step = [[int(b == c and a != d) for c, d in pairs] for a, b in pairs]

        ways = [1] * len(pairs)
        rolls = n - 2
        while rolls:
            if rolls & 1:
                ways = [sum(x * y for x, y in zip(row, ways)) % mod for row in step]
            rolls >>= 1
            if rolls:
                columns = list(zip(*step))
                step = [[sum(x * y for x, y in zip(row, column)) % mod for column in columns]
                        for row in step]
        return sum(ways) % mod
