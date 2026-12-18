# Time: O(n log n * k)
# Space: O(n * k)
# Topic: Greedy

from functools import cmp_to_key


class Solution:
    def largestNumber(self, nums: list[int]) -> str:
        words = [str(x) for x in nums]
        # a goes first exactly when a + b beats b + a; this order is transitive.
        words.sort(key=cmp_to_key(lambda a, b: (b + a > a + b) - (b + a < a + b)))
        out = "".join(words)
        return "0" if out[0] == "0" else out
