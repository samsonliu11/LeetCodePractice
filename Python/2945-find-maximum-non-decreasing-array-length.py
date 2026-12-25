# Time: O(n log n)
# Space: O(n)
# Topic: Dynamic Programming, Binary Search, Prefix Sum
from bisect import bisect_left
from itertools import accumulate


class Solution:
    def findMaximumLength(self, nums: list[int]) -> int:
        n = len(nums)
        sums = [0, *accumulate(nums)]
        # cut[i]: latest usable start of the last group for the first i numbers.
        cut, groups = [0] * (n + 2), [0] * (n + 1)
        for i in range(1, n + 1):
            cut[i] = max(cut[i], cut[i - 1])
            groups[i] = groups[cut[i]] + 1
            # The next group must reach the sum of the last one.
            ready = bisect_left(sums, 2 * sums[i] - sums[cut[i]])
            cut[ready] = max(cut[ready], i)
        return groups[n]
