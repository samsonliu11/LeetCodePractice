# Time: O(log n)
# Space: O(1)
# Topic: Math, Counting
class Solution:
    def countDigitOne(self, n: int) -> int:
        ones = 0
        place = 1
        while place <= n:
            higher, rest = divmod(n, 10 * place)
            # Each full cycle holds the digit one for `place` numbers; the last cycle may be cut short.
            ones += higher * place + min(max(rest - place + 1, 0), place)
            place *= 10
        return ones
