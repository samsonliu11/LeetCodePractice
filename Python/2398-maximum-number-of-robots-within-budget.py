# Time: O(n)
# Space: O(n)
# Topic: Sliding Window, Monotonic Deque
from collections import deque


class Solution:
    def maximumRobots(self, chargeTimes: list[int], runningCosts: list[int], budget: int) -> int:
        # Indices of decreasing charge times; the front is the window maximum.
        peaks = deque()
        start = running = 0
        for end, (charge, cost) in enumerate(zip(chargeTimes, runningCosts)):
            running += cost
            while peaks and chargeTimes[peaks[-1]] <= charge:
                peaks.pop()
            peaks.append(end)
            # The window never shrinks: only a longer affordable one can improve the answer.
            if chargeTimes[peaks[0]] + (end - start + 1) * running > budget:
                running -= runningCosts[start]
                if peaks[0] == start:
                    peaks.popleft()
                start += 1
        return len(chargeTimes) - start
