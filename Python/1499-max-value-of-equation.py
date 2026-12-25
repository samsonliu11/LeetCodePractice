# Time: O(n)
# Space: O(n)
# Topic: Monotonic Deque, Sliding Window
from collections import deque


class Solution:
    def findMaxValueOfEquation(self, points: list[list[int]], k: int) -> int:
        # For i < j the value is (y_i - x_i) + (x_j + y_j); the deque keeps useful i by falling key.
        best, window = float("-inf"), deque()
        for x, y in points:
            while window and window[0][0] < x - k:
                window.popleft()
            if window:
                best = max(best, window[0][1] + x + y)
            while window and window[-1][1] <= y - x:
                window.pop()
            window.append((x, y - x))
        return best
