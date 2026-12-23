# Time: O(1) amortized expected per set, O(1) per snap, O(log n) per get
# Space: O(number of set calls)
# Topic: Hash Table, Binary Search
from bisect import bisect_right


class SnapshotArray:

    def __init__(self, length: int):
        self.snap_id = 0
        # Only written indices are stored, as parallel (snap ids, values) histories.
        self.history = {}

    def set(self, index: int, val: int) -> None:
        snaps, values = self.history.setdefault(index, ([], []))
        if snaps and snaps[-1] == self.snap_id:
            values[-1] = val
        else:
            snaps.append(self.snap_id)
            values.append(val)

    def snap(self) -> int:
        self.snap_id += 1
        return self.snap_id - 1

    def get(self, index: int, snap_id: int) -> int:
        if index not in self.history:
            return 0
        snaps, values = self.history[index]
        position = bisect_right(snaps, snap_id)
        return values[position - 1] if position else 0
