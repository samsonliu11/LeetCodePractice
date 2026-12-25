# Time: O(n)
# Space: O(n)
# Topic: Prefix Sum, Sliding Window, Math
from itertools import accumulate


class Solution:
    def minMoves(self, nums: list[int], k: int) -> int:
        # Subtracting the rank turns "gather side by side" into "gather at one point".
        shifted = [at - rank for rank, at in enumerate(i for i, num in enumerate(nums) if num)]
        prefix = [0, *accumulate(shifted)]
        half = k // 2
        # The median is the best meeting point; with even k both middle values are equally good.
        return min(
            prefix[start + k] - prefix[start + k - half] - prefix[start + half] + prefix[start]
            for start in range(len(shifted) - k + 1)
        )
