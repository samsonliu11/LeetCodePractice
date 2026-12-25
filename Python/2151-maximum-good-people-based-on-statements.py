# Time: O(2^n * n)
# Space: O(n)
# Topic: Bit Manipulation, Enumeration, Backtracking
class Solution:
    def maximumGood(self, statements: list[list[int]]) -> int:
        n = len(statements)
        # praised[i], accused[i]: people whom i calls good or bad.
        praised = [sum(1 << j for j, x in enumerate(row) if x == 1) for row in statements]
        accused = [sum(1 << j for j, x in enumerate(row) if x == 0) for row in statements]
        best = 0
        for good in range(1 << n):
            size = good.bit_count()
            if size > best and all(praised[i] & ~good == 0 == accused[i] & good for i in range(n) if good >> i & 1):
                best = size
        return best
