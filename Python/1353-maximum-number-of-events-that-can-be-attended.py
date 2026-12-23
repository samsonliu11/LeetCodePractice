# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Heap
from heapq import heappop, heappush


class Solution:
    def maxEvents(self, events: list[list[int]]) -> int:
        events = sorted(events)
        open_ends = []
        attended = day = i = 0
        while i < len(events) or open_ends:
            if not open_ends:
                day = max(day, events[i][0])
            while i < len(events) and events[i][0] <= day:
                heappush(open_ends, events[i][1])
                i += 1
            # Attend the open event that expires first, skipping expired ones.
            if heappop(open_ends) >= day:
                attended += 1
                day += 1
        return attended
