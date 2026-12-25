# Time: O(n * m^3 * k) for n numbers, with small constants
# Space: O(m^2 * k)
# Topic: Dynamic Programming, Combinatorics, Bit Manipulation
from math import factorial


class Solution:
    def magicalSum(self, m: int, k: int, nums: list[int]) -> int:
        mod = 1_000_000_007
        inverse = [pow(factorial(t), -1, mod) for t in range(m + 1)]
        # ways[used, carry][bits]: weighted choices, with the binary sum settled below this index.
        ways = {(0, 0): [1] + [0] * k}
        for x in nums:
            weights = [pow(x, t, mod) * inverse[t] % mod for t in range(m + 1)]
            following = {}
            for (used, carry), row in ways.items():
                shifted = [0] + row[:-1]
                for t in range(m - used + 1):
                    total = carry + t
                    key, weight = (used + t, total >> 1), weights[t]
                    source = shifted if total & 1 else row
                    if key in following:
                        following[key] = [a + weight * b for a, b in zip(following[key], source)]
                    else:
                        following[key] = [weight * b for b in source]
            ways = {key: [a % mod for a in row] for key, row in following.items()}
        # The last carry adds its own set bits.
        result = sum(row[k - carry.bit_count()] for (used, carry), row in ways.items()
                     if used == m and carry.bit_count() <= k)
        return result * factorial(m) % mod
