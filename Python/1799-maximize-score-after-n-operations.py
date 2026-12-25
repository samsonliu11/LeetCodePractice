# Time: O(n^2 * 4^n)
# Space: O(4^n)
# Topic: Dynamic Programming, Bitmask, Number Theory
from math import gcd


class Solution:
    def maxScore(self, nums: list[int]) -> int:
        size = len(nums)
        pairs = [(1 << i | 1 << j, gcd(nums[i], nums[j])) for i in range(size) for j in range(i)]
        # best[mask]: top score once exactly the numbers in mask are gone.
        best = [0] * (1 << size)
        for mask in range(1, 1 << size):
            count = mask.bit_count()
            if count % 2 == 0:
                turn = count // 2
                best[mask] = max(best[mask ^ pair] + turn * common
                                 for pair, common in pairs if pair & mask == pair)
        return best[-1]
