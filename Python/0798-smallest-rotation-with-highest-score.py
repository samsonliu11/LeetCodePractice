# Time: O(n)
# Space: O(n)
# Topic: Array, Prefix Sum
from itertools import accumulate


class Solution:
    def bestRotation(self, nums: list[int]) -> int:
        n = len(nums)
        # Each rotation sends the first entry to the last index, where it always scores.
        change = [1] * n
        for i, num in enumerate(nums):
            # At this rotation the entry slips from index num to num - 1 and stops scoring.
            change[(i - num + 1) % n] -= 1
        # Scores relative to a common offset; max keeps the first of equal rotations.
        scores = list(accumulate(change))
        return max(range(n), key=scores.__getitem__)
