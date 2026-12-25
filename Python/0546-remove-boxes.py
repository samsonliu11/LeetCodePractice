# Time: O(r^3 * n) for r color runs
# Space: O(r^2 * n)
# Topic: Interval DP, Memoization
from functools import lru_cache
from itertools import groupby


class Solution:
    def removeBoxes(self, boxes: list[int]) -> int:
        # Boxes of one run always leave together, because (a + b)^2 >= a^2 + b^2.
        runs = [(color, len(list(group))) for color, group in groupby(boxes)]

        @lru_cache(None)
        def best(first: int, last: int, waiting: int) -> int:
            """Runs first..last, with `waiting` extra boxes of the first color glued to its left."""
            if first > last:
                return 0
            color, size = runs[first]
            size += waiting
            points = size * size + best(first + 1, last, 0)
            for middle in range(first + 2, last + 1):
                # Clear what lies between, so the block merges with a later run of its color.
                if runs[middle][0] == color:
                    merged = best(first + 1, middle - 1, 0) + best(middle, last, size)
                    points = max(points, merged)
            return points

        return best(0, len(runs) - 1, 0)
