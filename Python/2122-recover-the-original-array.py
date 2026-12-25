# Time: O(n^2)
# Space: O(n)
# Topic: Sorting, Queue, Enumeration
from collections import deque


class Solution:
    def recoverArray(self, nums: list[int]) -> list[int]:
        nums.sort()
        for partner in sorted(set(nums)):
            gap = partner - nums[0]
            if not gap or gap % 2:
                continue
            # Upper numbers still expected, in rising order.
            waiting, original = deque(), []
            for x in nums:
                if waiting and waiting[0] <= x:
                    if waiting.popleft() < x:
                        break
                else:
                    waiting.append(x + gap)
                    original.append(x + gap // 2)
            else:
                if not waiting:
                    return original
