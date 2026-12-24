# Time: O(n + V * 2^p) for values up to V = 30 and p = 6 shared primes
# Space: O(2^p)
# Topic: Dynamic Programming, Bitmask, Counting
from collections import Counter


class Solution:
    def numberOfGoodSubsets(self, nums: list[int]) -> int:
        mod = 10**9 + 7
        count = Counter(nums)
        shared = (2, 3, 5, 7, 11, 13)
        # ways[mask] counts selections whose product uses exactly the primes of mask.
        ways = [1] + [0] * ((1 << len(shared)) - 1)
        for value in range(2, 31):
            if not count[value] or any(value % (p * p) == 0 for p in (2, 3, 5)):
                continue
            factors = sum(1 << i for i, p in enumerate(shared) if value % p == 0)
            if not factors:
                # Primes above 13 divide no other value, so each is an independent optional choice.
                ways = [w * (1 + count[value]) % mod for w in ways]
                continue
            for mask in range(len(ways) - 1, -1, -1):
                if mask & factors == factors:
                    ways[mask] = (ways[mask] + ways[mask ^ factors] * count[value]) % mod
        # Drop the empty product, then let every one join freely.
        return (sum(ways) - 1) * pow(2, count[1], mod) % mod
