# Time: O(n^2)
# Space: O(n)
# Topic: Computational Geometry

from math import gcd


class Solution:
    def maxPoints(self, points: list[list[int]]) -> int:
        best = 1
        for i, (x1, y1) in enumerate(points):
            slopes = {}
            for x2, y2 in points[i + 1:]:
                dx, dy = x2 - x1, y2 - y1
                g = gcd(dx, dy)
                dx, dy = dx // g, dy // g
                # Canonical direction so opposite vectors share one key.
                if dx < 0 or (dx == 0 and dy < 0):
                    dx, dy = -dx, -dy
                slopes[(dx, dy)] = slopes.get((dx, dy), 0) + 1
            if slopes:
                best = max(best, 1 + max(slopes.values()))
        return best
