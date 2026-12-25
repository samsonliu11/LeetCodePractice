# Time: O(log n) search plus an O(n) block move per add, O(1) per count
# Space: O(n)
# Topic: Design, Intervals, Binary Search
from array import array
from bisect import bisect_right


class CountIntervals:

    def __init__(self):
        # Starts of the disjoint intervals in order; a compact array makes insertions cheap.
        self.starts = array('i')
        self.end_of = {}
        self.covered = 0

    def add(self, left: int, right: int) -> None:
        starts, end_of = self.starts, self.end_of
        first = last = bisect_right(starts, right)
        # Absorb every overlapping interval; each one disappears only once.
        while first and end_of[starts[first - 1]] >= left:
            first -= 1
            start = starts[first]
            end = end_of.pop(start)
            self.covered -= end - start + 1
            left, right = min(left, start), max(right, end)
        del starts[first:last]
        starts.insert(first, left)
        end_of[left] = right
        self.covered += right - left + 1

    def count(self) -> int:
        return self.covered
