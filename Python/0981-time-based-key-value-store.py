# Time: O(1) amortized expected per set, O(log n) per get
# Space: O(n)
# Topic: Hash Table, Binary Search
from bisect import bisect_right
from collections import defaultdict


class TimeMap:

    def __init__(self):
        self.times = defaultdict(list)
        self.values = defaultdict(list)

    def set(self, key: str, value: str, timestamp: int) -> None:
        # Timestamps arrive in increasing order, so each history stays sorted.
        self.times[key].append(timestamp)
        self.values[key].append(value)

    def get(self, key: str, timestamp: int) -> str:
        if key not in self.times:
            return ""
        position = bisect_right(self.times[key], timestamp)
        return self.values[key][position - 1] if position else ""
