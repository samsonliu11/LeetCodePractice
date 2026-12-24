# Time: O(log n + s) per addNum for s stored intervals, O(s) per getIntervals
# Space: O(s)
# Topic: Binary Search, Intervals, Design
from bisect import bisect_right


class SummaryRanges:
    def __init__(self):
        # Parallel sorted lists of disjoint, non-adjacent closed intervals.
        self.starts = []
        self.ends = []

    def addNum(self, value: int) -> None:
        starts, ends = self.starts, self.ends
        i = bisect_right(starts, value)
        if i and ends[i - 1] >= value:
            return
        joins_left = i > 0 and ends[i - 1] == value - 1
        joins_right = i < len(starts) and starts[i] == value + 1
        if joins_left and joins_right:
            del ends[i - 1], starts[i]
        elif joins_left:
            ends[i - 1] = value
        elif joins_right:
            starts[i] = value
        else:
            starts.insert(i, value)
            ends.insert(i, value)

    def getIntervals(self) -> list[list[int]]:
        return [[start, end] for start, end in zip(self.starts, self.ends)]
