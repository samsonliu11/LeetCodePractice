# Time: O(n)
# Space: O(n)
# Topic: Sliding Window, Monotonic Queue, Two Pointers
from collections import deque


class Solution:
    def countNonDecreasingSubarrays(self, nums: list[int], k: int) -> int:
        # Levels of the raised window from left to right: height and number of elements.
        levels = deque()
        total = cost = 0
        end = len(nums) - 1
        for start in range(end, -1, -1):
            x, size = nums[start], 1
            # The new first element lifts every level below it.
            while levels and levels[0][0] < x:
                height, count = levels.popleft()
                cost += (x - height) * count
                size += count
            levels.appendleft([x, size])
            while cost > k:
                level = levels[-1]
                cost -= level[0] - nums[end]
                end -= 1
                level[1] -= 1
                if not level[1]:
                    levels.pop()
            total += end - start + 1
        return total
