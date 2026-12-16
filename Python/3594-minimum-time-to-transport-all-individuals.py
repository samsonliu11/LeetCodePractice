# Time: O(m * 3^n * log(m * 2^n))
# Space: O(m * 2^n + 3^n)
# Topic: Shortest Path, Bitmask DP


import heapq
from math import floor


class Solution:
    def minTime(self, n: int, k: int, m: int, time: list[int], mul: list[float]) -> float:
        size = 1 << n
        full = size - 1
        slowest = [0] * size
        popcount = [0] * size
        for mask in range(1, size):
            low = mask & -mask
            slowest[mask] = max(slowest[mask ^ low], time[low.bit_length() - 1])
            popcount[mask] = popcount[mask ^ low] + 1
        groups = [[] for _ in range(size)]
        for mask in range(1, size):
            sub = mask
            while sub:
                if popcount[sub] <= k:
                    groups[mask].append(sub)
                sub = (sub - 1) & mask

        # State id = (camp * m + stage) * 2 + side, where side 0 means the boat is at camp.
        inf = float("inf")
        dist = [inf] * (size * m * 2)
        start = full * m * 2
        dist[start] = 0.0
        heap = [(0.0, start)]
        while heap:
            d, state = heapq.heappop(heap)
            if d > dist[state]:
                continue
            side = state & 1
            camp, stage = divmod(state >> 1, m)
            if camp == 0:
                return d
            factor = mul[stage]
            if side == 0:
                for group in groups[camp]:
                    cost = slowest[group] * factor
                    nxt = (((camp ^ group) * m + (stage + floor(cost)) % m) << 1) | 1
                    if d + cost < dist[nxt]:
                        dist[nxt] = d + cost
                        heapq.heappush(heap, (d + cost, nxt))
            else:
                away = full ^ camp
                while away:
                    low = away & -away
                    away ^= low
                    cost = time[low.bit_length() - 1] * factor
                    nxt = ((camp | low) * m + (stage + floor(cost)) % m) << 1
                    if d + cost < dist[nxt]:
                        dist[nxt] = d + cost
                        heapq.heappush(heap, (d + cost, nxt))
        return -1.0
