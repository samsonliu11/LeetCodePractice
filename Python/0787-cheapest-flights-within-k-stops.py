# Time: O(k * E)
# Space: O(V)
# Topic: Graph, Bellman-Ford
from math import inf


class Solution:
    def findCheapestPrice(self, n: int, flights: list[list[int]], src: int, dst: int, k: int) -> int:
        cost = [inf] * n
        cost[src] = 0
        for _ in range(k + 1):
            # Reading the previous round caps each round at one extra flight.
            updated = cost[:]
            for start, end, price in flights:
                if cost[start] + price < updated[end]:
                    updated[end] = cost[start] + price
            if updated == cost:
                break
            cost = updated
        return -1 if cost[dst] == inf else cost[dst]
