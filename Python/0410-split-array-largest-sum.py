# Time: O(n + k * log n * log S) for array sum S
# Space: O(n)
# Topic: Binary Search, Prefix Sum, Greedy
from bisect import bisect_right
from itertools import accumulate


class Solution:
    def splitArray(self, nums: list[int], k: int) -> int:
        prefix = [0, *accumulate(nums)]
        n = len(nums)

        def fits(limit: int) -> bool:
            # Greedily extending every part leaves the least work for the remaining ones.
            start = 0
            for _ in range(k):
                start = bisect_right(prefix, prefix[start] + limit, start) - 1
                if start == n:
                    return True
            return False

        low, high = max(nums), prefix[-1]
        while low < high:
            middle = (low + high) // 2
            if fits(middle):
                high = middle
            else:
                low = middle + 1
        # Splitting a part further never raises the maximum, so using fewer parts is allowed.
        return low
