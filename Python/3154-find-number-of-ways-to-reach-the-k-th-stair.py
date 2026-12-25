# Time: O(log k)
# Space: O(1)
# Topic: Combinatorics, Math, Bit Manipulation
from math import comb


class Solution:
    def waysToReachStair(self, k: int) -> int:
        total = jumps = 0
        # j jumps lead from 1 to 2^j; the surplus is stepped down, at most once between jumps.
        while (surplus := 2**jumps - k) <= jumps + 1:
            if surplus >= 0:
                total += comb(jumps + 1, surplus)
            jumps += 1
        return total
