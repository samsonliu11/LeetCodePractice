# Time: O(m log^2 m)
# Space: O(m)
# Topic: Binary Search, Greedy, Heap
from heapq import heappop, heappush
from typing import List


class Solution:
    def earliestSecondToMarkIndices(self, nums: List[int], changeIndices: List[int]) -> int:
        n, m = len(nums), len(changeIndices)
        # A reset is best used at the first chance; it only pays off for values above 1.
        gain, seen = [0] * m, set()
        for second, i in enumerate(changeIndices):
            if i not in seen and nums[i - 1] > 1:
                gain[second] = nums[i - 1]
            seen.add(i)
        work = sum(nums) + n

        def enough(seconds: int) -> bool:
            # Scanning backwards, each kept reset reserves one later second for its mark.
            free, kept = 0, []
            for second in range(seconds - 1, -1, -1):
                if gain[second]:
                    heappush(kept, gain[second])
                    if free:
                        free -= 1
                        continue
                    # No later second is left: give up the least valuable reset.
                    heappop(kept)
                free += 1
            return work - sum(kept) - len(kept) <= free

        low, high = n, m + 1
        while low < high:
            middle = (low + high) // 2
            if enough(middle):
                high = middle
            else:
                low = middle + 1
        return low if low <= m else -1
