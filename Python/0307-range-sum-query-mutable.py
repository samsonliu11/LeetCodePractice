# Time:  O(n) init, O(log(n)) per update and query
# Space: O(n)
# Topic: Segment Tree


class NumArray:
    """Iterative bottom-up segment tree: leaves at tree[n:], node i covers 2i and 2i + 1."""

    def __init__(self, nums: list[int]):
        self.n = len(nums)
        self.tree = [0] * self.n + nums
        for i in range(self.n - 1, 0, -1):
            self.tree[i] = self.tree[2 * i] + self.tree[2 * i + 1]

    def update(self, index: int, val: int) -> None:
        i = index + self.n
        self.tree[i] = val
        while i > 1:
            i >>= 1
            self.tree[i] = self.tree[2 * i] + self.tree[2 * i + 1]

    def sumRange(self, left: int, right: int) -> int:
        total = 0
        lo, hi = left + self.n, right + self.n + 1
        while lo < hi:
            if lo & 1:
                total += self.tree[lo]
                lo += 1
            if hi & 1:
                hi -= 1
                total += self.tree[hi]
            lo >>= 1
            hi >>= 1
        return total
