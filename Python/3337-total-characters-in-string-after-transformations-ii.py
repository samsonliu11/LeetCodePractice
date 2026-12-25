# Time: O(a^3 log t + n) for alphabet size a
# Space: O(a^2)
# Topic: Matrix Exponentiation, Counting, Math
class Solution:
    def lengthAfterTransformations(self, s: str, t: int, nums: list[int]) -> int:
        mod = 1_000_000_007
        # power[i][j]: letters j produced from one letter i after the current power of two steps.
        power = [[0] * 26 for _ in range(26)]
        for i, spread in enumerate(nums):
            for step in range(1, spread + 1):
                power[i][(i + step) % 26] = 1
        # length[i]: size of the string grown from letter i.
        length = [1] * 26
        while t:
            if t & 1:
                length = [sum(map(int.__mul__, row, length)) % mod for row in power]
            t >>= 1
            if t:
                columns = list(zip(*power))
                power = [[sum(map(int.__mul__, row, column)) % mod for column in columns] for row in power]
        return sum(length[ord(c) - 97] for c in s) % mod
