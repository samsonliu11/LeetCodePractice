# Time: O(1) expected per operation
# Space: O(active trips + routes)
# Topic: Hash Table, Design
from collections import defaultdict


class UndergroundSystem:

    def __init__(self):
        self.active = {}
        self.routes = defaultdict(lambda: [0, 0])

    def checkIn(self, id: int, stationName: str, t: int) -> None:
        self.active[id] = (stationName, t)

    def checkOut(self, id: int, stationName: str, t: int) -> None:
        start, entered = self.active.pop(id)
        route = self.routes[start, stationName]
        route[0] += t - entered
        route[1] += 1

    def getAverageTime(self, startStation: str, endStation: str) -> float:
        total, trips = self.routes[startStation, endStation]
        return total / trips
