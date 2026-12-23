# Time: O(n log n + n * k)
# Space: O(n)
# Topic: Dynamic Programming, Binary Search
from bisect import bisect_left


class Solution:
    def maxValue(self, events: list[list[int]], k: int) -> int:
        events = sorted(events, key=lambda event: event[1])
        ends = [end for _, end, _ in events]
        # compatible[i] counts events that end strictly before event i starts.
        compatible = [bisect_left(ends, start) for start, _, _ in events]
        values = [value for _, _, value in events]
        previous = [0] * (len(events) + 1)
        for _ in range(k):
            current = [0]
            best = 0
            for earlier, value in zip(compatible, values):
                candidate = previous[earlier] + value
                if candidate > best:
                    best = candidate
                current.append(best)
            if current == previous:
                break
            previous = current
        return previous[-1]
