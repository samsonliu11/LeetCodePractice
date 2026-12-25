# Time: O(n)
# Space: O(v) for v distinct values
# Topic: Dynamic Programming, Hash Table, Counting
from collections import defaultdict


class Solution:
    def sumOfGoodSubsequences(self, nums: list[int]) -> int:
        mod = 1_000_000_007
        # Number and total of good subsequences by last value.
        count, total = defaultdict(int), defaultdict(int)
        for x in nums:
            fresh = 1 + count[x - 1] + count[x + 1]
            total[x] = (total[x] + total[x - 1] + total[x + 1] + fresh * x) % mod
            count[x] = (count[x] + fresh) % mod
        return sum(total.values()) % mod
