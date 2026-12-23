# Time: O(n)
# Space: O(n)
# Topic: Sliding Window, Monotonic Deque
from collections import deque


class Solution:
    def longestSubarray(self, nums: list[int], limit: int) -> int:
        highs = deque()
        lows = deque()
        left = 0
        for num in nums:
            while highs and highs[-1] < num:
                highs.pop()
            highs.append(num)
            while lows and lows[-1] > num:
                lows.pop()
            lows.append(num)
            # The window slides without shrinking, so its final size is the best one.
            if highs[0] - lows[0] > limit:
                if highs[0] == nums[left]:
                    highs.popleft()
                if lows[0] == nums[left]:
                    lows.popleft()
                left += 1
        return len(nums) - left
