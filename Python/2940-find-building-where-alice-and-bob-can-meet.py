# Time: O((n + q) log n + q)
# Space: O(n + q)
# Topic: Monotonic Stack, Binary Search
from bisect import bisect_left


class Solution:
    def leftmostBuildingQueries(self, heights: list[int], queries: list[list[int]]) -> list[int]:
        answers = [-1] * len(queries)
        waiting = [[] for _ in heights]
        for i, (a, b) in enumerate(queries):
            a, b = min(a, b), max(a, b)
            if a == b or heights[a] < heights[b]:
                answers[i] = b
            else:
                # Both must climb to a building right of b that is taller than a.
                waiting[b].append((heights[a], i))
        # Buildings right of the scan that are taller than everything before them, nearest last;
        # negated heights ascend, as bisect requires.
        taller, indices = [], []
        for b in range(len(heights) - 1, -1, -1):
            for height, i in waiting[b]:
                position = bisect_left(taller, -height) - 1
                if position >= 0:
                    answers[i] = indices[position]
            while taller and -taller[-1] <= heights[b]:
                taller.pop()
                indices.pop()
            taller.append(-heights[b])
            indices.append(b)
        return answers
