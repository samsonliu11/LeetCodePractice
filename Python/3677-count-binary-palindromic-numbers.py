# Time: O(log n)
# Space: O(log n)
# Topic: Bit Manipulation, Math, Counting
class Solution:
    def countBinaryPalindromes(self, n: int) -> int:
        if n == 0:
            return 1
        length = n.bit_length()
        # Zero, and for each shorter length the free bits of the upper half behind the leading one.
        total = 1 + sum(1 << (size - 1) // 2 for size in range(1, length))
        # Same length: all smaller upper halves fit, the equal one if its mirror image does.
        upper = n >> length // 2
        total += upper - (1 << (length - 1) // 2)
        half = f"{upper:b}"
        mirrored = int(half + half[::-1][length % 2:], 2)
        return total + (mirrored <= n)
