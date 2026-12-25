# Time: O(n) construction, O(log n) per gather, O(log n) amortized per filled row in scatter
# Space: O(n)
# Topic: Design, Segment Tree, Fenwick Tree, Greedy
class BookMyShow:
    def __init__(self, n: int, m: int):
        self.seats = m
        self.leaves = 1 << (n - 1).bit_length()
        # most[v]: largest number of free seats of a row below v; used is a Fenwick tree.
        self.most = [m] * (2 * self.leaves)
        self.used = [0] * (n + 1)
        # Every row before this one is full.
        self.first = 0

    def _take(self, row: int, count: int) -> None:
        v = row + self.leaves
        most = self.most
        most[v] -= count
        while v > 1:
            v //= 2
            left, right = most[2 * v], most[2 * v + 1]
            most[v] = left if left > right else right
        row += 1
        while row < len(self.used):
            self.used[row] += count
            row += row & -row

    def gather(self, k: int, maxRow: int) -> list[int]:
        most = self.most
        if most[1] < k:
            return []
        v = 1
        while v < self.leaves:
            v = 2 * v if most[2 * v] >= k else 2 * v + 1
        row = v - self.leaves
        if row > maxRow:
            return []
        seat = self.seats - most[v]
        self._take(row, k)
        return [row, seat]

    def scatter(self, k: int, maxRow: int) -> bool:
        free, i = (maxRow + 1) * self.seats, maxRow + 1
        while i:
            free -= self.used[i]
            i &= i - 1
        if free < k:
            return False
        while k:
            count = min(k, self.most[self.first + self.leaves])
            if count:
                self._take(self.first, count)
                k -= count
            if k:
                self.first += 1
        return True
