# Time: O(n^2 * S / w)
# Space: O(n * S / w)
# Topic: Dynamic Programming

class Solution:
    def splitArraySameAverage(self, nums: list[int]) -> bool:
        n, total = len(nums), sum(nums)
        half = n // 2
        # reach[c] is a bitset of every sum achievable with exactly c chosen elements.
        reach = [0] * (half + 1)
        reach[0] = 1
        for x in nums:
            for c in range(half, 0, -1):
                reach[c] |= reach[c - 1] << x
        for c in range(1, half + 1):
            if total * c % n == 0 and reach[c] >> (total * c // n) & 1:
                return True
        return False
