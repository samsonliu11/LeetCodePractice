# Time: O(n log n)
# Space: O(n)
# Topic: Fenwick Tree

from bisect import bisect_left, bisect_right


class Solution:
    def countRangeSum(self, nums: list[int], lower: int, upper: int) -> int:
        prefix = [0]
        for x in nums:
            prefix.append(prefix[-1] + x)
        values = sorted(set(prefix))
        size = len(values)
        tree = [0] * (size + 1)

        def query(i: int) -> int:
            total = 0
            while i > 0:
                total += tree[i]
                i &= i - 1
            return total

        count = 0
        for p in prefix:
            # Earlier prefixes q with lower <= p - q <= upper lie in [p - upper, p - lower].
            lo = bisect_left(values, p - upper)
            hi = bisect_right(values, p - lower)
            count += query(hi) - query(lo)
            i = bisect_left(values, p) + 1
            while i <= size:
                tree[i] += 1
                i += i & -i
        return count
