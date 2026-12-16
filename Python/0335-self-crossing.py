# Time: O(n)
# Space: O(1)
# Topic: Computational Geometry


class Solution:
    def isSelfCrossing(self, distance: list[int]) -> bool:
        d = distance
        for i in range(3, len(d)):
            # Segment i hits segment i-3 (inward spiral).
            if d[i] >= d[i - 2] and d[i - 1] <= d[i - 3]:
                return True
            # Segment i touches segment i-4 head-on.
            if i >= 4 and d[i - 1] == d[i - 3] and d[i] + d[i - 4] >= d[i - 2]:
                return True
            # Segment i hits segment i-5 after an outward then inward turn.
            if (i >= 5 and d[i - 2] >= d[i - 4] and d[i - 1] <= d[i - 3]
                    and d[i] + d[i - 4] >= d[i - 2] and d[i - 1] + d[i - 5] >= d[i - 3]):
                return True
        return False
