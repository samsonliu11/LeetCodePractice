# Time: O(m * 3^n * log(m * 2^n)) at most, limited to groups of k
# Space: O(m * 2^n + 3^n)
# Topic: Shortest Path, Bitmask, Graph, Heap (Priority Queue)
from heapq import heappop, heappush


class Solution:
    def minTime(self, n: int, k: int, m: int, time: list[int], mul: list[float]) -> float:
        if k == 1 and n > 1:
            return -1.0
        everyone, far = (1 << n) - 1, float("inf")
        order = sorted(range(n), key=time.__getitem__)

        def groups(base):
            # Groups that may leave, listed by their slowest member.
            faster = [0]
            for i in order:
                if base >> i & 1:
                    joined = [group | 1 << i for group in faster if group.bit_count() < k]
                    yield time[i], joined
                    faster += joined

        # States: people still at the base, stage; one table per side of the boat.
        base_cost = [[far] * m for _ in range(1 << n)]
        away_cost = [[far] * m for _ in range(1 << n)]
        base_cost[everyone][0] = 0.0
        heap, known = [(0.0, everyone, 0, True)], {}
        while heap:
            spent, base, stage, home = heappop(heap)
            if not base:
                return spent
            if spent > (base_cost if home else away_cost)[base][stage]:
                continue
            if home:
                if base not in known:
                    known[base] = list(groups(base))
                for slowest, leaving in known[base]:
                    trip = slowest * mul[stage]
                    total, there = spent + trip, (stage + int(trip)) % m
                    for group in leaving:
                        costs = away_cost[base ^ group]
                        if total < costs[there]:
                            costs[there] = total
                            heappush(heap, (total, base ^ group, there, False))
                continue
            # Anyone on the far side may bring the boat back.
            for person in range(n):
                if not base >> person & 1:
                    trip = time[person] * mul[stage]
                    total, here = spent + trip, (stage + int(trip)) % m
                    if total < base_cost[base | 1 << person][here]:
                        base_cost[base | 1 << person][here] = total
                        heappush(heap, (total, base | 1 << person, here, True))
        return -1.0
