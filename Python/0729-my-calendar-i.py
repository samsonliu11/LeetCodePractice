# Time: O(log n) search plus O(n) list insertion per book
# Space: O(n)
# Topic: Binary Search, Intervals
from bisect import bisect_right


class MyCalendar:

    def __init__(self):
        # Disjoint half-open bookings, so both lists are sorted in the same order.
        self.starts = []
        self.ends = []

    def book(self, startTime: int, endTime: int) -> bool:
        position = bisect_right(self.ends, startTime)
        if position < len(self.starts) and self.starts[position] < endTime:
            return False
        self.starts.insert(position, startTime)
        self.ends.insert(position, endTime)
        return True
