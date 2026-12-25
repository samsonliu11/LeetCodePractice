# Time: O(m^3 log n) for m = r - l + 1 values
# Space: O(m^2)
# Topic: Matrix Exponentiation, Dynamic Programming, Math
from operator import mul


class Solution:
    def zigZagArrays(self, n: int, l: int, r: int) -> int:
        mod, m = 1_000_000_007, r - l + 1
        # Arrays ending with a rise to v extend, by mirror symmetry, those ending at m - 1 - u for u < v.
        power = [[int(m - 1 - w < v) for w in range(m)] for v in range(m)]
        ways, steps = [1] * m, n - 1
        while steps:
            if steps & 1:
                ways = [sum(map(mul, row, ways)) % mod for row in power]
            steps >>= 1
            if steps:
                columns = list(zip(*power))
                power = [[sum(map(mul, row, column)) % mod for column in columns] for row in power]
        return 2 * sum(ways) % mod
