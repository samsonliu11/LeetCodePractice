# Time: O(n)
# Space: O(n)
# Topic: Prefix Sum, Hash Table, Number Theory, Counting
from collections import Counter
from itertools import accumulate
from math import gcd


class Solution:
    def numGoodSubarrays(self, nums: list[int], k: int) -> int:
        residues = Counter(total % k for total in accumulate(nums, initial=0))
        good = sum(count * (count - 1) // 2 for count in residues.values())
        # Only subarrays of one repeated value occur more than once.
        for value, count in Counter(nums).items():
            step = k // gcd(k, value)
            good -= sum(count - length for length in range(step, count + 1, step))
        return good
