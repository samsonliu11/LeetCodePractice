# Time: O(n log n)
# Space: O(n)
# Topic: Computational Geometry, Sliding Window

import math


class Solution:
    def visiblePoints(self, points: list[list[int]], angle: int, location: list[int]) -> int:
        lx, ly = location
        same = 0
        angles = []
        for x, y in points:
            if x == lx and y == ly:
                same += 1
            else:
                angles.append(math.degrees(math.atan2(y - ly, x - lx)))
        angles.sort()
        # Append each angle shifted by 360 so windows can wrap past the negative x-axis.
        angles += [a + 360 for a in angles]
        best = 0
        left = 0
        limit = angle + 1e-9
        for right, a in enumerate(angles):
            while a - angles[left] > limit:
                left += 1
            best = max(best, right - left + 1)
        return same + min(best, len(angles) // 2)
