# Time: O(n^2)
# Space: O(n)
# Topic: Dynamic Programming, Prefix Sum
from itertools import accumulate


class Solution:
    def numPermsDISequence(self, s: str) -> int:
        mod = 10**9 + 7
        # ways[r]: arrangements so far whose last number has relative rank r among those placed.
        ways = [1]
        for letter in s:
            if letter == "I":
                # The previous rank must be one of 0..r-1.
                ways = [0, *accumulate(ways)]
            else:
                # The previous rank must be r or more; equal ranks shift up by one.
                ways = [*accumulate(reversed(ways))][::-1] + [0]
            ways = [count % mod for count in ways]
        return sum(ways) % mod
