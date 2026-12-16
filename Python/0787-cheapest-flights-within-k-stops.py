# Time: O(k * E)
# Space: O(n)
# Topic: Shortest Path, Dynamic Programming


class Solution:
    def findCheapestPrice(self, n: int, flights: list[list[int]], src: int, dst: int, k: int) -> int:
        inf = float("inf")
        cost = [inf] * n
        cost[src] = 0
        # Round r relaxes from the previous round's costs, so paths use at most r + 1 flights.
        for _ in range(k + 1):
            nxt = cost[:]
            for u, v, price in flights:
                if cost[u] + price < nxt[v]:
                    nxt[v] = cost[u] + price
            cost = nxt
        return -1 if cost[dst] == inf else cost[dst]
