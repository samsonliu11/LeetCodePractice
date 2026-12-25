# Time: O(n) build, O(log n) per query
# Space: O(n)
# Topic: Bit Manipulation, Prefix Sum, Binary Search
from bisect import bisect_left, bisect_right


class MajorityChecker:
    FIELD = 16

    def __init__(self, arr: list[int]):
        self.places = {}
        # votes[i] packs, in 16-bit fields, how often each value bit is set in arr[:i].
        self.votes = [0]
        spread = {}
        for i, value in enumerate(arr):
            if value not in spread:
                spread[value] = sum(1 << self.FIELD * bit for bit in range(15) if value >> bit & 1)
                self.places[value] = []
            self.places[value].append(i)
            self.votes.append(self.votes[-1] + spread[value])

    def query(self, left: int, right: int, threshold: int) -> int:
        # A strict majority also wins every bit, so the bit winners spell the only candidate.
        ones = self.votes[right + 1] - self.votes[left]
        candidate, bit = 0, 1
        while ones:
            if 2 * (ones & 0xFFFF) > right - left + 1:
                candidate |= bit
            ones >>= self.FIELD
            bit <<= 1
        places = self.places.get(candidate, ())
        count = bisect_right(places, right) - bisect_left(places, left)
        return candidate if count >= threshold else -1
