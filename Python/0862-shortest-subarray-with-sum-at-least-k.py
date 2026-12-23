# Time: O(n)
# Space: O(n)
# Topic: Prefix Sum, Monotonic Deque
from collections import deque


class Solution:
    def shortestSubarray(self, nums: list[int], k: int) -> int:
        best = len(nums) + 1
        # (prefix sum, end) pairs with strictly increasing sums.
        starts = deque([(0, 0)])
        total = 0
        for end, num in enumerate(nums, 1):
            total += num
            # A start that already works can only give longer subarrays later.
            while starts and total - starts[0][0] >= k:
                best = min(best, end - starts.popleft()[1])
            while starts and starts[-1][0] >= total:
                starts.pop()
            starts.append((total, end))
        return best if best <= len(nums) else -1
