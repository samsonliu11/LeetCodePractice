# Time: O(n * m)
# Space: O(m)
# Topic: Dynamic Programming, Prefix Sum, Matrix
from itertools import accumulate
from math import isqrt


class Solution:
    def numberOfRoutes(self, grid: list[str], d: int) -> int:
        mod = 1_000_000_007
        m = len(grid[0])
        rise = isqrt(d * d - 1)

        def spread(ways, reach):
            # Sums over all columns within reach.
            sums = [0, *accumulate(ways)]
            return [sums[min(m, c + reach + 1)] - sums[max(0, c - reach)] for c in range(m)]

        arrived, total = [1] * m, None
        for row in reversed(grid):
            if total is not None:
                arrived = spread(total, rise)
            arrived = [ways % mod if cell == "." else 0 for ways, cell in zip(arrived, row)]
            # Routes with a sideways move within d as well as those without; never onto the same cell.
            total = [ways % mod if cell == "." else 0 for ways, cell in zip(spread(arrived, d), row)]
        return sum(total) % mod
