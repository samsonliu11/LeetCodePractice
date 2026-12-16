# Time: O(n log n)
# Space: O(n)
# Topic: Computational Geometry, Sorting


class Solution:
    def minimumLines(self, stockPrices: list[list[int]]) -> int:
        points = sorted(stockPrices)
        lines = 0
        for i in range(1, len(points)):
            x2, y2 = points[i]
            x1, y1 = points[i - 1]
            if i >= 2:
                x0, y0 = points[i - 2]
                # Exact cross-multiplication avoids floating-point slope comparisons.
                if (y1 - y0) * (x2 - x1) == (y2 - y1) * (x1 - x0):
                    continue
            lines += 1
        return lines
