# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Heap
from heapq import heappop, heappush


class Solution:
    def minRefuelStops(self, target: int, startFuel: int, stations: list[list[int]]) -> int:
        reach = startFuel
        passed = []
        stops = 0
        for position, fuel in (*stations, (target, 0)):
            # Refuel retroactively at the richest station already passed.
            while reach < position:
                if not passed:
                    return -1
                reach -= heappop(passed)
                stops += 1
            heappush(passed, -fuel)
        return stops
