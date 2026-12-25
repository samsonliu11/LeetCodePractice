# Time: O(s) for s listed stops
# Space: O(s)
# Topic: Graph, Breadth-First Search, Hash Table
from collections import defaultdict


class Solution:
    def numBusesToDestination(self, routes: list[list[int]], source: int, target: int) -> int:
        if source == target:
            return 0
        serving = defaultdict(list)
        for bus, stops in enumerate(routes):
            for stop in stops:
                serving[stop].append(bus)

        boarded = [False] * len(routes)
        frontier, buses = [source], 0
        while frontier:
            buses += 1
            reached = []
            for stop in frontier:
                # Popping the stop and flagging the bus expands each of them only once.
                for bus in serving.pop(stop, ()):
                    if not boarded[bus]:
                        boarded[bus] = True
                        reached.extend(routes[bus])
            if target in reached:
                return buses
            frontier = reached
        return -1
