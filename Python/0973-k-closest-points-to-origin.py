# Time: O(n log k)
# Space: O(k)
# Topic: Heap, Geometry
from heapq import nsmallest


class Solution:
    def kClosest(self, points: list[list[int]], k: int) -> list[list[int]]:
        # Squared distances give the same order without floating-point error.
        return nsmallest(k, points, key=lambda point: point[0] ** 2 + point[1] ** 2)
