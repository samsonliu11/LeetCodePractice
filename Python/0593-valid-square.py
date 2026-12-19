# Time: O(1)
# Space: O(1)
# Topic: Geometry

from itertools import combinations


class Solution:
    def validSquare(self, p1: list[int], p2: list[int], p3: list[int], p4: list[int]) -> bool:
        dists = sorted(
            (a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2 for a, b in combinations((p1, p2, p3, p4), 2)
        )
        # Four equal positive sides plus two equal diagonals of twice the squared side.
        return dists[0] > 0 and dists[0] == dists[3] and dists[4] == dists[5] == 2 * dists[0]
