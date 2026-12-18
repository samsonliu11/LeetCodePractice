# Time: O(n)
# Space: O(n)
# Topic: Computational Geometry

class Solution:
    def isRectangleCover(self, rectangles: list[list[int]]) -> bool:
        x1 = min(r[0] for r in rectangles)
        y1 = min(r[1] for r in rectangles)
        x2 = max(r[2] for r in rectangles)
        y2 = max(r[3] for r in rectangles)
        area = 0
        corners = set()
        for a, b, c, d in rectangles:
            area += (c - a) * (d - b)
            # Interior corners cancel in pairs or fours; only the outer four survive an exact cover.
            corners ^= {(a, b), (a, d), (c, b), (c, d)}
        return area == (x2 - x1) * (y2 - y1) and corners == {(x1, y1), (x1, y2), (x2, y1), (x2, y2)}
