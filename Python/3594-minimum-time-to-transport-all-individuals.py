# Time: O(m * 3^n * log(m * 2^n))
# Space: O(m * 2^n)
# Topic: Shortest Path, Bitmask DP


import heapq
from math import floor


class Solution:
    def minTime(self, n: int, k: int, m: int, time: list[int], mul: list[float]) -> float:
        full = (1 << n) - 1
        slowest = [0] * (1 << n)
        for mask in range(1, 1 << n):
            low = mask & -mask
            slowest[mask] = max(slowest[mask ^ low], time[low.bit_length() - 1])
        groups = [[] for _ in range(1 << n)]
        for mask in range(1, 1 << n):
            sub = mask
            while sub:
                if bin(sub).count("1") <= k:
                    groups[mask].append(sub)
                sub = (sub - 1) & mask
        people = [[i for i in range(n) if mask >> i & 1] for mask in range(1 << n)]

        # State: (people still at camp, stage, boat at camp?).
        dist = {}
        heap = [(0.0, full, 0, True)]
        while heap:
            d, camp, stage, boat_at_camp = heapq.heappop(heap)
            key = (camp, stage, boat_at_camp)
            if key in dist:
                continue
            dist[key] = d
            if camp == 0:
                return d
            if boat_at_camp:
                for group in groups[camp]:
                    cost = slowest[group] * mul[stage]
                    nxt = (camp ^ group, (stage + floor(cost)) % m, False)
                    if nxt not in dist:
                        heapq.heappush(heap, (d + cost, *nxt))
            else:
                for r in people[full ^ camp]:
                    cost = time[r] * mul[stage]
                    nxt = (camp | 1 << r, (stage + floor(cost)) % m, True)
                    if nxt not in dist:
                        heapq.heappush(heap, (d + cost, *nxt))
        return -1.0
