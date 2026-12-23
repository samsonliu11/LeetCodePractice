# Time: O(n log n)
# Space: O(n)
# Topic: Dynamic Programming, Binary Search
from bisect import bisect_right


class Solution:
    def jobScheduling(self, startTime: list[int], endTime: list[int], profit: list[int]) -> int:
        # best[i] is the top profit among jobs ending no later than ends[i].
        ends = [0]
        best = [0]
        for end, start, gain in sorted(zip(endTime, startTime, profit)):
            total = best[bisect_right(ends, start) - 1] + gain
            if total > best[-1]:
                ends.append(end)
                best.append(total)
        return best[-1]
