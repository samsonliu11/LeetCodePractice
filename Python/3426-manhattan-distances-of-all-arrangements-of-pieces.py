# Time: O(k) for the binomial coefficient
# Space: O(1)
# Topic: Combinatorics, Math
from math import comb


class Solution:
    def distanceSum(self, m: int, n: int, k: int) -> int:
        # Sums of |i - j| over pairs are C(size + 1, 3), once for each choice in the other direction.
        distances = comb(m + 1, 3) * n * n + comb(n + 1, 3) * m * m
        # Every pair of cells is completed by k - 2 further pieces.
        return distances * comb(m * n - 2, k - 2) % 1_000_000_007
