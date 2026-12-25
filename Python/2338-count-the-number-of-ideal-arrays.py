# Time: O(m log m) for m = maxValue
# Space: O(m)
# Topic: Combinatorics, Number Theory, Math
from math import comb


class Solution:
    def idealArrays(self, n: int, maxValue: int) -> int:
        mod = 10**9 + 7
        # The last value fixes the prime factors; each of e equal ones joins at any of n places.
        spread = [comb(n - 1 + e, e) % mod for e in range(maxValue.bit_length())]
        ways = [1] * (maxValue + 1)
        rest = list(range(maxValue + 1))
        for prime in range(2, maxValue + 1):
            # Primes are the numbers that no smaller prime has reduced.
            if rest[prime] == prime:
                for multiple in range(prime, maxValue + 1, prime):
                    exponent = 0
                    while rest[multiple] % prime == 0:
                        rest[multiple] //= prime
                        exponent += 1
                    ways[multiple] = ways[multiple] * spread[exponent] % mod
        return sum(ways[1:]) % mod
