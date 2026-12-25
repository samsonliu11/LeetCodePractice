# Time: O(n)
# Space: O(n)
# Topic: Geometry, Math, Greedy
class Solution:
    def minimumDistance(self, points: list[list[int]]) -> int:
        # The largest Manhattan distance is the larger spread of x + y and x - y.
        sums = [x + y for x, y in points]
        differences = [x - y for x, y in points]
        extremes = {pick(range(len(points)), key=axis.__getitem__)
                    for axis in (sums, differences) for pick in (min, max)}
        best = float("inf")
        for i in extremes:
            spreads = []
            for axis in (sums, differences):
                rest = axis[:i] + axis[i + 1:]
                spreads.append(max(rest) - min(rest))
            best = min(best, max(spreads))
        return best
