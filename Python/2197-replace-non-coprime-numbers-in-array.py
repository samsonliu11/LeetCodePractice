# Time: O(n log v)
# Space: O(n)
# Topic: Stack, Number Theory
from math import gcd


class Solution:
    def replaceNonCoprimes(self, nums: list[int]) -> list[int]:
        stack = []
        for x in nums:
            # A merged number may now share a factor with the one before it.
            while stack and (common := gcd(stack[-1], x)) > 1:
                x = stack.pop() // common * x
            stack.append(x)
        return stack
