# Time: O(n + log v) for largest value v
# Space: O(1)
# Topic: Math, Number Theory
from math import gcd


class Solution:
    def isGoodArray(self, nums: list[int]) -> bool:
        # By Bezout's identity the integer combinations are exactly the multiples of the gcd.
        return gcd(*nums) == 1
