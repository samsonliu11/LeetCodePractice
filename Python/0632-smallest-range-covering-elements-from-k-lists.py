# Time: O(N log k) for N values in k lists
# Space: O(k)
# Topic: Heap, Two Pointers
from heapq import heapify, heappop, heapreplace


class Solution:
    def smallestRange(self, nums: list[list[int]]) -> list[int]:
        # One candidate per list: (value, list index, position).
        heads = [(values[0], i, 0) for i, values in enumerate(nums)]
        heapify(heads)
        highest = max(values[0] for values in nums)
        best = [heads[0][0], highest]
        while True:
            low, i, position = heads[0]
            # Strict improvement keeps the smaller left end among equal widths.
            if highest - low < best[1] - best[0]:
                best = [low, highest]
            position += 1
            if position == len(nums[i]):
                return best
            value = nums[i][position]
            highest = max(highest, value)
            heapreplace(heads, (value, i, position))
