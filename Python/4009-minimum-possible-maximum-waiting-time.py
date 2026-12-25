# Time: O(n * f * d) for fuel f and demand d
# Space: O(n * f * d)
# Topic: Dynamic Programming, Memoization, Simulation
from functools import cache


class Solution:
    def minMaxWaitingTime(self, demand: list[int], fuel: list[int]) -> int:

        @cache
        def best(i, fuel0, fuel1, busy0, busy1):
            # (cars served from i on, minus the longest wait); busy times count from now.
            if i == len(demand):
                return 0, 0
            need, options = demand[i], [(0, 0)]
            if fuel0 >= need:
                served, wait = best(i + 1, fuel0 - need, fuel1, need, max(busy1 - busy0, 0))
                options.append((served + 1, min(wait, -busy0)))
            if fuel1 >= need:
                served, wait = best(i + 1, fuel0, fuel1 - need, max(busy0 - busy1, 0), need)
                options.append((served + 1, min(wait, -busy1)))
            return max(options)

        served, wait = best(0, *fuel, 0, 0)
        return -wait if served else -1
