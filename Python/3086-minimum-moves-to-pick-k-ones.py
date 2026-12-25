# Time: O(n)
# Space: O(n)
# Topic: Greedy, Prefix Sum, Sliding Window, Median
from itertools import accumulate


class Solution:
    def minimumMoves(self, nums: list[int], k: int, maxChanges: int) -> int:
        ones = [i for i, x in enumerate(nums) if x]
        sums = [0, *accumulate(ones)]
        needed = max(0, k - maxChanges)
        best = float("inf")
        # At most three existing ones are cheaper than created ones, which cost two moves.
        for size in range(needed, min(needed + 3, k, len(ones)) + 1):
            half = size // 2
            nearest = min(sums[end] - sums[end - half] - sums[end - size + half] + sums[end - size]
                          for end in range(size, len(ones) + 1))
            best = min(best, nearest + 2 * (k - size))
        return best
