# Time: O(2^t * n + 2^t * 3^t * t) for t targets
# Space: O(2^t * t)
# Topic: Dynamic Programming, Bitmask, Number Theory, Heap (Priority Queue)
from heapq import nsmallest
from math import lcm


class Solution:
    def minimumIncrements(self, nums: list[int], target: list[int]) -> int:
        size, full = len(target), (1 << len(target)) - 1
        common = [lcm(*(y for i, y in enumerate(target) if mask >> i & 1)) for mask in range(full + 1)]
        # At most size - 1 numbers serve other subsets, so the cheapest few per subset suffice.
        useful = set()
        for multiple in set(common):
            useful.update(i for _, i in nsmallest(size, [(-x % multiple, i) for i, x in enumerate(nums)]))
        # best[mask]: least cost to serve the targets in mask.
        best = [0] + [float("inf")] * full
        for i in useful:
            costs = [-nums[i] % multiple for multiple in common]
            for mask in range(full, 0, -1):
                part = mask
                while part:
                    best[mask] = min(best[mask], best[mask ^ part] + costs[part])
                    part = (part - 1) & mask
        return best[full]
