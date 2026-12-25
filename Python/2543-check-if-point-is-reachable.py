# Time: O(log min(x, y))
# Space: O(1)
# Topic: Math, Number Theory
from math import gcd


class Solution:
    def isReachable(self, targetX: int, targetY: int) -> bool:
        # Subtraction keeps the gcd and doubling at most doubles it.
        common = gcd(targetX, targetY)
        return common & (common - 1) == 0
