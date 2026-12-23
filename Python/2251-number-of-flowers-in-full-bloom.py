# Time: O((n + p) log n) for n flowers and p people
# Space: O(n)
# Topic: Sorting, Binary Search
from bisect import bisect_left, bisect_right


class Solution:
    def fullBloomFlowers(self, flowers: list[list[int]], people: list[int]) -> list[int]:
        starts = sorted(start for start, _ in flowers)
        ends = sorted(end for _, end in flowers)
        # Ends are inclusive: a flower counts as gone only when end < arrival.
        return [bisect_right(starts, time) - bisect_left(ends, time) for time in people]
