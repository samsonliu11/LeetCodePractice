# Time: O(n log n)
# Space: O(n)
# Topic: Fenwick Tree, Prefix Sum, Binary Search
from bisect import bisect_left, bisect_right
from itertools import accumulate


class Solution:
    def distantSubarrays(self, nums: list[int], goal: int, k: int) -> int:
        n = len(nums)
        prefixes = list(accumulate(nums, initial=0))
        order = sorted(prefixes)
        tree = [0] * (n + 2)

        def seen(i):
            # Earlier prefix sums among the i smallest ones.
            count = 0
            while i:
                count += tree[i]
                i &= i - 1
            return count

        total = n * (n + 1) // 2
        if k == 0:
            return total
        for prefix in prefixes:
            # Remove the starts whose sum lies strictly within k of the goal.
            total -= seen(bisect_left(order, prefix - goal + k)) - seen(bisect_right(order, prefix - goal - k))
            i = bisect_left(order, prefix) + 1
            while i <= n + 1:
                tree[i] += 1
                i += i & -i
        return total
