# Time: O(n + m * 3^m)
# Space: O(2^m)
# Topic: Bitmask DP

from collections import Counter


class Solution:
    def canDistribute(self, nums: list[int], quantity: list[int]) -> bool:
        m = len(quantity)
        # Each customer uses one value, so only the m largest counts can ever matter.
        counts = sorted(Counter(nums).values(), reverse=True)[:m]
        full = (1 << m) - 1
        need = [0] * (1 << m)
        for mask in range(1, 1 << m):
            low = mask & -mask
            need[mask] = need[mask ^ low] + quantity[low.bit_length() - 1]
        reachable = {0}
        for c in counts:
            nxt = set(reachable)
            for done in reachable:
                rest = full ^ done
                sub = rest
                while sub:
                    if need[sub] <= c:
                        nxt.add(done | sub)
                    sub = (sub - 1) & rest
            if full in nxt:
                return True
            reachable = nxt
        return full in reachable
