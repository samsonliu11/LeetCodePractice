# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Heap and Priority Queue

import heapq


class Solution:
    def minRefuelStops(self, target: int, startFuel: int, stations: list[list[int]]) -> int:
        passed = []
        reach = startFuel
        stops = 0
        i = 0
        while reach < target:
            while i < len(stations) and stations[i][0] <= reach:
                heapq.heappush(passed, -stations[i][1])
                i += 1
            if not passed:
                return -1
            # Refuel retroactively at the largest station already within reach.
            reach -= heapq.heappop(passed)
            stops += 1
        return stops
