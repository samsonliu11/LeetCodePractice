# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Heap, Sorting
from heapq import heappop, heappush


class Solution:
    def maxPerformance(self, n: int, speed: list[int], efficiency: list[int], k: int) -> int:
        fastest = []
        total = best = 0
        # Each engineer in turn sets the minimum efficiency for the k fastest seen so far.
        for lowest, pace in sorted(zip(efficiency, speed), reverse=True):
            heappush(fastest, pace)
            total += pace
            if len(fastest) > k:
                total -= heappop(fastest)
            best = max(best, total * lowest)
        return best % (10**9 + 7)
