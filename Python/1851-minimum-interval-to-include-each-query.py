# Time: O((n + q) log(n + q))
# Space: O(n + q)
# Topic: Heap, Sorting, Intervals
from heapq import heappop, heappush


class Solution:
    def minInterval(self, intervals: list[list[int]], queries: list[int]) -> list[int]:
        intervals = sorted(intervals)
        answers = {}
        started = []
        i = 0
        for query in sorted(set(queries)):
            while i < len(intervals) and intervals[i][0] <= query:
                left, right = intervals[i]
                heappush(started, (right - left + 1, right))
                i += 1
            # Queries only grow, so an interval that ended can be dropped for good.
            while started and started[0][1] < query:
                heappop(started)
            answers[query] = started[0][0] if started else -1
        return [answers[query] for query in queries]
