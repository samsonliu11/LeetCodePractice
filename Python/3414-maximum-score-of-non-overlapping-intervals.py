# Time: O(n log n)
# Space: O(n)
# Topic: Dynamic Programming, Binary Search, Sorting
from bisect import bisect_left


class Solution:
    def maximumWeight(self, intervals: list[list[int]]) -> list[int]:
        order = sorted((end, start, weight, i) for i, (start, end, weight) in enumerate(intervals))
        ends = [item[0] for item in order]
        # best[p][c]: (minus weight, indices) for c intervals among the first p; the minimum wins.
        best = [[(0, [])] + [None] * 4]
        for end, start, weight, i in order:
            before, now = best[bisect_left(ends, start)], best[-1][:]
            for c in range(4):
                if before[c]:
                    option = before[c][0] - weight, sorted(before[c][1] + [i])
                    if now[c + 1] is None or option < now[c + 1]:
                        now[c + 1] = option
            best.append(now)
        return min(option for option in best[-1] if option)[1]
