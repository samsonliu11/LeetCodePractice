# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Sorting, Binary Search, Prefix Sum
from bisect import bisect_right
from itertools import accumulate


class Solution:
    def maximumBeauty(self, flowers: list[int], newFlowers: int, target: int, full: int, partial: int) -> int:
        n = len(flowers)
        flowers = sorted(min(x, target) for x in flowers)
        sums = [0, *accumulate(flowers)]
        # level[j]: flowers needed to raise the first j + 1 gardens to the size of the last of them.
        level = [x * (j + 1) - sums[j + 1] for j, x in enumerate(flowers)]
        best, left = 0, newFlowers
        for incomplete in range(n, -1, -1):
            if incomplete < n:
                left -= target - flowers[incomplete]
                if left < 0:
                    break
            beauty = (n - incomplete) * full
            if incomplete:
                if flowers[incomplete - 1] == target:
                    # Already complete, so it cannot count as incomplete.
                    continue
                raised = bisect_right(level, left, 0, incomplete)
                beauty += min(target - 1, (left + sums[raised]) // raised) * partial
            best = max(best, beauty)
        return best
