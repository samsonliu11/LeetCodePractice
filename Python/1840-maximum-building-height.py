# Time: O(r log r) for r restrictions
# Space: O(r)
# Topic: Greedy, Sorting
class Solution:
    def maxBuilding(self, n: int, restrictions: list[list[int]]) -> int:
        limits = sorted([1, 0] if i < 0 else list(restrictions[i])
                        for i in range(-1, len(restrictions)))
        if limits[-1][0] != n:
            limits.append([n, n - 1])
        # Slopes of at most 1 pass every limit on to both sides.
        for (left, low), after in zip(limits, limits[1:]):
            after[1] = min(after[1], low + after[0] - left)
        for i in range(len(limits) - 2, -1, -1):
            gap = limits[i + 1][0] - limits[i][0]
            limits[i][1] = min(limits[i][1], limits[i + 1][1] + gap)
        # Between two attained limits the skyline rises from both ends and meets in the middle.
        return max((a + b + right - left) // 2
                   for (left, a), (right, b) in zip(limits, limits[1:]))
