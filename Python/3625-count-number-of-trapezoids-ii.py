# Time: O(n^2)
# Space: O(n^2)
# Topic: Geometry, Hash Table, Counting
from collections import Counter


class Solution:
    def countTrapezoids(self, points: list[list[int]]) -> int:
        lines, middles = Counter(), Counter()
        for i, (x1, y1) in enumerate(points):
            for x2, y2 in points[:i]:
                dx, dy = x2 - x1, y2 - y1
                # Equal fractions round to equal floats, and different ones here stay apart.
                slope, offset = (dy / dx, (y1 * dx - x1 * dy) / dx) if dx else (None, x1)
                lines[slope, offset] += 1
                middles[(x1 + x2, y1 + y2), slope] += 1

        def mixed_pairs(counts):
            # Pairs that agree in the first part of the key and differ in the second.
            groups, same = Counter(), 0
            for (key, _), count in counts.items():
                groups[key] += count
                same += count * count
            return (sum(count * count for count in groups.values()) - same) // 2

        # Parallelograms have two parallel pairs of sides; their diagonals share the midpoint.
        return mixed_pairs(lines) - mixed_pairs(middles)
