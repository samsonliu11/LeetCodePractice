# Time: O(log n) per addNum, O(1) per findMedian
# Space: O(n)
# Topic: Heap, Data Stream
from heapq import heappush, heappushpop


class MedianFinder:

    def __init__(self):
        # lower is a negated max-heap holding the extra element when the count is odd.
        self.lower = []
        self.upper = []

    def addNum(self, num: int) -> None:
        if len(self.lower) == len(self.upper):
            heappush(self.lower, -heappushpop(self.upper, num))
        else:
            heappush(self.upper, -heappushpop(self.lower, -num))

    def findMedian(self) -> float:
        if len(self.lower) > len(self.upper):
            return float(-self.lower[0])
        return (self.upper[0] - self.lower[0]) / 2
