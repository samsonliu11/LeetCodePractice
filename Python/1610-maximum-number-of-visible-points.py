# Time: O(n log n)
# Space: O(n)
# Topic: Geometry, Sorting, Sliding Window
from math import atan2, degrees


class Solution:
    def visiblePoints(self, points: list[list[int]], angle: int, location: list[int]) -> int:
        px, py = location
        directions = sorted(degrees(atan2(y - py, x - px)) for x, y in points if (x, y) != (px, py))
        n = len(directions)
        # A second turn lets the window pass the starting direction.
        directions += [direction + 360 for direction in directions]
        best = start = 0
        for end, direction in enumerate(directions):
            while direction - directions[start] > angle + 1e-9:
                start += 1
            best = max(best, end - start + 1)
        return best + len(points) - n
