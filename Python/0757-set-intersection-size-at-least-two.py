# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Sorting, Intervals
class Solution:
    def intersectionSizeTwo(self, intervals: list[list[int]]) -> int:
        size, second, last = 0, -1, -1
        # By end; on equal ends the shorter interval first, since it implies the longer ones.
        for start, end in sorted(intervals, key=lambda span: (span[1], -span[0])):
            if start > last:
                size += 2
                second, last = end - 1, end
            elif start > second:
                # Only the last point is inside; adding the end keeps both points rightmost.
                size += 1
                second, last = last, end
        return size
