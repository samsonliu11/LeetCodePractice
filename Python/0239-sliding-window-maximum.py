# Time: O(n)
# Space: O(k)
# Topic: Sliding Window, Monotonic Deque
from collections import deque


class Solution:
    def maxSlidingWindow(self, nums: list[int], k: int) -> list[int]:
        # Indices whose values strictly decrease; the front is the window maximum.
        candidates = deque()
        result = []
        for i, num in enumerate(nums):
            while candidates and nums[candidates[-1]] <= num:
                candidates.pop()
            candidates.append(i)
            if candidates[0] == i - k:
                candidates.popleft()
            if i >= k - 1:
                result.append(nums[candidates[0]])
        return result
