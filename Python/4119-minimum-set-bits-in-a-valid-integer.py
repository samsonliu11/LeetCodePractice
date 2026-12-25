# Time: O(n + b * 2^b / w) for b = 17 bits and machine words of w bits
# Space: O(n + 2^b)
# Topic: Bit Manipulation, Bitmask, Sliding Window, Dynamic Programming
from itertools import accumulate
from operator import and_


class Solution:
    def minSetBits(self, nums: list[int], k: int) -> int:
        # Window ANDs from running ANDs inside blocks of k, forwards and backwards.
        n, bits = len(nums), 17
        ahead, behind = [], []
        for start in range(0, n, k):
            block = nums[start:start + k]
            ahead += accumulate(block, and_)
            behind += reversed(list(accumulate(reversed(block), and_)))
        windows = set(map(and_, behind, ahead[k - 1:]))
        if 0 in windows:
            return -1
        # Bit m of covered: some window AND is a subset of m.
        size = 1 << bits
        covered = sum(1 << window for window in windows)
        for step in (1 << bit for bit in range(bits)):
            without = ((1 << size) - 1) // ((1 << step) + 1)
            covered |= (covered & without) << step
        # A valid number is one whose complement covers no window.
        flags = f"{covered:0{size}b}"[::-1]
        return bits - max(mask.bit_count() for mask, flag in enumerate(flags) if flag == "0")
