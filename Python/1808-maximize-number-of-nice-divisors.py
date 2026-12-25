# Time: O(log n)
# Space: O(1)
# Topic: Math, Greedy
class Solution:
    def maxNiceDivisors(self, primeFactors: int) -> int:
        mod = 10**9 + 7
        if primeFactors <= 3:
            return primeFactors
        # Exponents that sum to primeFactors multiply to the count; threes give the largest product.
        threes, rest = divmod(primeFactors, 3)
        if rest == 1:
            # 2 * 2 beats 3 * 1.
            return 4 * pow(3, threes - 1, mod) % mod
        return max(rest, 1) * pow(3, threes, mod) % mod
